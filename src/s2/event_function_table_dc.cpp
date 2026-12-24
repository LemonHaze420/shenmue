#include "s2/flag_wind_dc.hpp"
#include "s2/navigation.hpp"
#include "s2/blur_figure_pose_dc.hpp"
#include "s2/telephone_cord_dc.hpp"
#include "s2/event_overlay.hpp"
#include "s2/help_icon_dc.hpp"
#include "s2/maze_dc.hpp"
#include "s2/effect_fft.hpp"
#include "s2/hlib.hpp"
#include "s2/screen_film.hpp"
#include "s2/input_dc.hpp"
#include "s2/camera_dc.hpp"
#include "s2/frame_dc.hpp"
#include "s2/inventory_dc.hpp"
#include "s2/lighting.hpp"
#include "s2/motion_work_dc.hpp"
#include "s2/npc_data_dc.hpp"
#include "s2/weather.hpp"
#include "s2/motion_ground_dc.hpp"
#include "s2/scene_data.hpp"
#include "s2/texture_dc.hpp"
#include "s2/ui_state_dc.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/event_vector_dc.hpp"
#include "s2/search_state_dc.hpp"
#include "s2/scalar_math_dc.hpp"
#include "s2/field_event_dc.hpp"
#include "s2/minigame_random.hpp"
#include "s2/date_time.hpp"
#include "s2/pause.hpp"
#include "s2/map_visibility_dc.hpp"
#include "s2/load_title.hpp"

#include "s2/lcdm_dc.hpp"
#include "s2/model_image_component_dc.hpp"
#include "s2/event_character_state_dc.hpp"
#include "s2/fight.hpp"
#include "s2/fight_stage.hpp"
#include "s2/battle_qte.hpp"
#include "s2/extra_telop.hpp"
#include "s2/gauge.hpp"
#include "s2/battle_qte_sprites.hpp"
#include "s2/reflector_board_dc.hpp"
#include "s2/object_xforms.hpp"
#include "s2/osage_dc.hpp"
#include "s2/particle_effects.hpp"
#include "s2/arcade_modules_dc.hpp"
#include "s2/magic_room_dc.hpp"
#include "s2/handcuffs_dc.hpp"
#include "s2/scenario_dc.hpp"
#include "s2/air_dc.hpp"
#include "s2/author_controller_dc.hpp"
#include "s2/party_companion.hpp"
#include "s2/pawn_shop.hpp"
#include "s2/memo_dc.hpp"
#include "s2/moves_scroll.hpp"
#include "s2/scenario_control_dc.hpp"

namespace shenmue {
namespace s2 {
std::int32_t EV_authSceneCtrl(std::int32_t operation);
}
} // namespace shenmue
#include "s2/author_load_dc.hpp"
#include "s2/area_event.hpp"
#include "s2/area_jump_dc.hpp"
#include "s2/button_mediation_runtime_dc.hpp"
#include "s2/camera_spline_dc.hpp"
#include "s2/camera_sequence_dc.hpp"
#include "s2/character_dc.hpp"
#include "s2/character_draw_tasks_dc.hpp"
#include "s2/character_pose_dc.hpp"
#include "s2/cloth_dc.hpp"
#include "s2/character_state_flags_dc.hpp"
#include "s2/conversation_dc.hpp"
#include "s2/conversation_playback_dc.hpp"
#include "s2/debug.hpp"
#include "s2/door_state_dc.hpp"
#include "s2/door_control_dc.hpp"
#include "s2/debug_screen_dc.hpp"
#include "s2/event_character_dc.hpp"
#include "s2/event_character_model_dc.hpp"
#include "s2/event_character_transform_dc.hpp"
#include "s2/face_controller_dc.hpp"
#include "s2/field_collision_dc.hpp"
#include "s2/field_query_dc.hpp"
#include "s2/flag_startup_dc.hpp"
#include "s2/flag_context_dc.hpp"
#include "s2/fog_dc.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/hand_dc.hpp"
#include "s2/dynamic_tracks.hpp"
#include "s2/hand_pose_dc.hpp"
#include "s2/legacy_hud_text_dc.hpp"
#include "s2/legacy_sprite_dc.hpp"
#include "s2/lens_flare_dc.hpp"
#include "s2/load_title_dc.hpp"
#include "s2/title_dc.hpp"
#include "s2/map_event_character_dc.hpp"
#include "s2/map_event_transition_dc.hpp"
#include "s2/map_models_dc.hpp"
#include "s2/qron_dc.hpp"
#include "s2/map_load_dc.hpp"
#include "s2/math.hpp"
#include "s2/model_dc.hpp"
#include "s2/navi.hpp"
#include "s2/motion_node_dc.hpp"
#include "s2/motion_registry_dc.hpp"
#include "s2/motion_snapshot_capture_dc.hpp"
#include "s2/motion_snapshot_control_dc.hpp"
#include "s2/player_config_dc.hpp"
#include "s2/player_control_state_dc.hpp"
#include "s2/player_model_dc.hpp"
#include "s2/player_readiness_dc.hpp"
#include "s2/player_stats_dc.hpp"
#include "s2/window.hpp"
#include "s2/world_render.hpp"
#include "s2/save_screen_state_dc.hpp"
#include "s2/scenario_flags_dc.hpp"
#include "s2/search_dc.hpp"
#include "s2/sound_program.hpp"
#include "s2/sound_table_dc.hpp"
#include "s2/speak_icon_state_dc.hpp"
#include "s2/speak_icon_setup_dc.hpp"
#include "s2/system_modules_dc.hpp"
#include "s2/weather_data_dc.hpp"
#include "s2/weather_dc.hpp"
#include "s2/weather_particles_dc.hpp"
#include "s2/advice.hpp"
#include "s2/elevator.hpp"
#include "s2/event_character_control_dc.hpp"
#include "s2/event_film_dc.hpp"
#include "s2/event_package_dc.hpp"
#include "s2/face_eye_control_dc.hpp"
#include "s2/game_display_dc.hpp"
#include "s2/prop_dc.hpp"
#include "s2/search_runtime_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
namespace shenmue {
namespace dc {
namespace sdk {
void SetMT7VertexColourType(std::int32_t type);
}
} // namespace dc
} // namespace shenmue
namespace shenmue {
namespace s2 {
void nlSetTexanimUV(float u, float v);
void ApplyTexAnimUVs(void *mesh);
void RecursiveApplyTexAnimUVs(MT7Node *node);
void UpdateModelTextureCoordinates(MT7ModelChunk *model);
void ReleaseNamedTexture_Wrapper(std::int32_t index);
void EV_LoadNPCTable(const char *filename);
std::int32_t ReleaseNpcForRouteReload(shen_name name);
std::int32_t ReleaseNpcForRouteReloadAndStoreCount(shen_name name);
} // namespace s2
} // namespace shenmue
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
namespace shenmue { namespace s2 {
void SetOmakeVideoCount(std::uint32_t count);
void SetFireInstanceCameraOffset(std::uint32_t index, std::int32_t instance, float offset);
std::uint32_t GetOmakeVideoCount();
void AddLightPriority(std::int32_t light);
void InitializeMazeNavigationTrail();
void InitializeShipSpray();
void AssignShipSprayPosition(const Vector3 &position);
void AssignShipSprayYaw(std::int32_t yaw);
void HIKI_Enqueue();
void AssignHikiYaw(std::int32_t yaw, std::int32_t reserved);
void mazeSetCurrentRefCount(std::uint32_t count);
std::uint32_t mazeGetCurrentRefCount();
void Queue_OP_StaffRoll();
std::uint32_t SetNpcColdResetMode(std::uint32_t mode);
std::uint32_t GetLoadingPhaseFlags();
void SetLoadingPhaseFlags(std::uint32_t flags);
void AssignShipSprayLocalPosition(const Vector3 *position);
void AssignHikiPosition(const Vector3 *position);
void AssignHikiLocalPosition(const Vector3 *position);
void AssignHikiRotation(std::int32_t yaw);
std::int32_t ResetAllNpcRouteStates();
void ReleaseNpcScriptRouteOwner();
std::int32_t npcStartPlayEntityAtPos(shen_name name, shen_name point, const Vector3 *position, std::int32_t yaw);
void SetPlayerCashOrMoney(std::int32_t amount, std::int32_t mode, std::int32_t step);
void SetChildObjectFlagByIndex(Character *character, std::uint8_t mode);
void AssignMapFacialClip(shen_name speaker, const std::int16_t *clip);
std::int32_t IsMainIconInputAdmitted();
void ReleaseLoadTitleFade();
void StopNpcFollowingMotionForEvent(shen_name name);
void SetFireCameraOffset(std::uint32_t index, float offset);
std::int32_t GetMagicRoomState3();
void SetNewNpcBatchCountOverride(std::int32_t mode, std::int32_t count);
void EV_ChangeToMovieTask(std::int32_t movie);
void EV_ReleaseLoadTitleFade();
void EventDebugTextPositionNullsub(std::int32_t, std::int32_t);
void EventDebugLogNullsub(const char *);
void SetShipSprayFadeRate(float rate);
void InitializeDakuSpray();
void SetDakuSprayPosition(std::uint32_t index, const Vector3 &position);
void SetDakuSpraySize(std::uint32_t index, float width, float height);
void SetDakuSprayColour(std::uint32_t index, std::uint32_t colour);
std::int32_t RegisterNpcFlags(shen_name name, std::uint32_t flags, std::int32_t operation);
#if defined(SHENMUE_TARGET_S2_DC_EU)
std::int32_t GetGameLanguage();
std::int32_t GetRenderCallbackState();
#endif
} }
#endif

extern "C" {
#if !SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Event_SetMoneyRelatedUIElement() asm("_shenmue_s2_event_SetMoneyRelatedUIElement");
#endif
void Event_SetPersistentHelpIconState() asm("_shenmue_s2_event_SetPersistentHelpIconState");
void Event_dynaReadEvaluate() asm("_shenmue_s2_event_dynaReadEvaluate");
void Event_DebugLogToScreen() asm("_shenmue_s2_event_DebugLogToScreen");
void Event_BeginPrimarySampleExecution() asm("_shenmue_s2_event_BeginPrimarySampleExecution");
void Event_EVS_LoopCamera() asm("_shenmue_s2_event_EVS_LoopCamera");
void Event_CreateFallingParticleEffect() asm("_shenmue_s2_event_CreateFallingParticleEffect");
void Event_CreateSmokeEffect() asm("_shenmue_s2_event_CreateSmokeEffect");
void Event_AuthorPrintMessage() asm("_shenmue_s2_event_AuthorPrintMessage");
void Event_EV_LoadAudio() asm("_shenmue_s2_event_EV_LoadAudio");
void Event_SetupControlSpeakAndUI() asm("_shenmue_s2_event_SetupControlSpeakAndUI");
#if !SHENMUE_S2_GCC295
void Event_SetMoneyRelatedUIElementAlternative() asm("_shenmue_s2_event_SetMoneyRelatedUIElementAlternative");
#endif
void Event_EV_EventSetUpHelpIcon_0() asm("_shenmue_s2_event_EV_EventSetUpHelpIcon_0");
void Event_vfSetMoveInstructionConfiguration() asm("_shenmue_s2_event_vfSetMoveInstructionConfiguration");
void Event_CreateEventCharacter() asm("_shenmue_s2_event_CreateEventCharacter");
void Event_shenStartFGST() asm("_shenmue_s2_event_shenStartFGST");
void Event_shenInitFightData() asm("_shenmue_s2_event_shenInitFightData");
void Event_StartFightDefeat() asm("_shenmue_s2_event_StartFightDefeat");
void Event_vfmQueueFightStart() asm("_shenmue_s2_event_vfmQueueFightStart");
void Event_GetBtlStatus() asm("_shenmue_s2_event_GetBtlStatus");
void Event_vfCopyPosFromEntity() asm("_shenmue_s2_event_vfCopyPosFromEntity");
void Event_j_vfUpdateFlagsFor() asm("_shenmue_s2_event_j_vfUpdateFlagsFor");
void Event_GetFightRuntime() asm("_shenmue_s2_event_GetFightRuntime");
void Event_btlGetCharaFlag() asm("_shenmue_s2_event_btlGetCharaFlag");
void Event_check_dead_status() asm("_shenmue_s2_event_check_dead_status");
void Event_SetCharaTargetTransformOffset() asm("_shenmue_s2_event_SetCharaTargetTransformOffset");
void Event_CopyMotionTransition() asm("_shenmue_s2_event_CopyMotionTransition");
void Event_RequestMotionTargetFacing() asm("_shenmue_s2_event_RequestMotionTargetFacing");
void Event_figpAssignModeFor() asm("_shenmue_s2_event_figpAssignModeFor");
void Event_figpSetFlagsBlendForBlur() asm("_shenmue_s2_event_figpSetFlagsBlendForBlur");
void Event_FindScenarioModelNode() asm("_shenmue_s2_event_FindScenarioModelNode");
void Event_figpSetFlagModesFor() asm("_shenmue_s2_event_figpSetFlagModesFor");
void Event_vfStageObjectAssignMotFlagsAlternative() asm("_shenmue_s2_event_vfStageObjectAssignMotFlagsAlternative");
void Event_BeginSecondarySampleExecution() asm("_shenmue_s2_event_BeginSecondarySampleExecution");
void Event_vfmDispatchControl() asm("_shenmue_s2_event_vfmDispatchControl");
void Event_RestoreFightStageObject() asm("_shenmue_s2_event_RestoreFightStageObject");
void Event_SetFightStateFlags() asm("_shenmue_s2_event_SetFightStateFlags");
void Event_SetFightFrame() asm("_shenmue_s2_event_SetFightFrame");
void Event_GetFightMotionRuntime() asm("_shenmue_s2_event_GetFightMotionRuntime");
void Event_imgmGetPosXYZ() asm("_shenmue_s2_event_imgmGetPosXYZ");
void Event_imgmSetHandPos() asm("_shenmue_s2_event_imgmSetHandPos");
void Event_ResetScenarioRegisteredCallbacks() asm("_shenmue_s2_event_ResetScenarioRegisteredCallbacks");
void Event_getSpecialBonePos() asm("_shenmue_s2_event_getSpecialBonePos");
void Event_LoadFogDefinition() asm("_shenmue_s2_event_LoadFogDefinition");
void Event_DrawPIN() asm("_shenmue_s2_event_DrawPIN");
void Event_Matrix4x4_ApplyRotationAroundTransform_0() asm("_shenmue_s2_event_Matrix4x4_ApplyRotationAroundTransform_0");
void Event_FindChunkInCurrentMapInfo() asm("_shenmue_s2_event_FindChunkInCurrentMapInfo");
void Event_EV_wthrApplyRainGroups() asm("_shenmue_s2_event_EV_wthrApplyRainGroups");
void Event_SetWeatherInstruction() asm("_shenmue_s2_event_SetWeatherInstruction");
void Event_AdvanceScenarioExecution() asm("_shenmue_s2_event_AdvanceScenarioExecution");
void Event_SetHighModelAndFaceFlagsForChara() asm("_shenmue_s2_event_SetHighModelAndFaceFlagsForChara");
void Event_LoadBlurModelForCharacter_0() asm("_shenmue_s2_event_LoadBlurModelForCharacter_0");
void Event_OpenPAWNShop() asm("_shenmue_s2_event_OpenPAWNShop");
void Event_IsPAWNShopOpen() asm("_shenmue_s2_event_IsPAWNShopOpen");
void Event_ClosePAWNShop() asm("_shenmue_s2_event_ClosePAWNShop");
void Event_EV_vfBattleUtil() asm("_shenmue_s2_event_EV_vfBattleUtil");
void Event_AllocateMaterialSoundEffect() asm("_shenmue_s2_event_AllocateMaterialSoundEffect");
void Event_GenerateFFT() asm("_shenmue_s2_event_GenerateFFT");
void Event_BuildLightingTableFrom() asm("_shenmue_s2_event_BuildLightingTableFrom");
void Event_CalculateFieldCollision() asm("_shenmue_s2_event_CalculateFieldCollision");
void Event_ApplyFFTWaveformToStripTree() asm("_shenmue_s2_event_ApplyFFTWaveformToStripTree");
void Event_ApplyFFTWaveformForModelChunk() asm("_shenmue_s2_event_ApplyFFTWaveformForModelChunk");
void Event_AssignNextTaskInQueueByDepth() asm("_shenmue_s2_event_AssignNextTaskInQueueByDepth");
void Event_qteBattleUtil() asm("_shenmue_s2_event_qteBattleUtil");
void Event_ConfigureFieldCollisionForModel() asm("_shenmue_s2_event_ConfigureFieldCollisionForModel");
void Event_TransformFieldCollisionForModel() asm("_shenmue_s2_event_TransformFieldCollisionForModel");
void Event_SetPropSlotTransform() asm("_shenmue_s2_event_SetPropSlotTransform");
#if !SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Event_SetNpcFlag() asm("_shenmue_s2_event_SetNpcFlag");
#endif
void Event_AssignAnimatedFlag() asm("_shenmue_s2_event_AssignAnimatedFlag");
void Event_AssignLightParams() asm("_shenmue_s2_event_AssignLightParams");
void Event_FindFieldGroundHeight() asm("_shenmue_s2_event_FindFieldGroundHeight");
void Event_LoadLegacyFiles() asm("_shenmue_s2_event_LoadLegacyFiles");
void Event_ActivatePartyCompanion() asm("_shenmue_s2_event_ActivatePartyCompanion");
void Event_DeactivatePartyCompanion() asm("_shenmue_s2_event_DeactivatePartyCompanion");
void Event_PTYCUtils() asm("_shenmue_s2_event_PTYCUtils");
#if !SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
void Event_npcStreamOrLoadHuman() asm("_shenmue_s2_event_npcStreamOrLoadHuman");
#endif
void Event_CloseMoveLearning() asm("_shenmue_s2_event_CloseMoveLearning");
void Event_vfAddGeneratorPoint() asm("_shenmue_s2_event_vfAddGeneratorPoint");
void Event_CreateSplashEffect() asm("_shenmue_s2_event_CreateSplashEffect");
void Event_TestScriptCameraSplineCollision() asm("_shenmue_s2_event_TestScriptCameraSplineCollision");
void Event_ToggleStreetFighterUI() asm("_shenmue_s2_event_ToggleStreetFighterUI");
void Event_GetCharaUnknownStatus() asm("_shenmue_s2_event_GetCharaUnknownStatus");
void Event_SetScenarioCharacterAnimation() asm("_shenmue_s2_event_SetScenarioCharacterAnimation");
void Event_IsScenarioCharacterAnimationPaused() asm("_shenmue_s2_event_IsScenarioCharacterAnimationPaused");
void Event_SetScenarioCharacterAnimationFlags() asm("_shenmue_s2_event_SetScenarioCharacterAnimationFlags");
void Event_SetScenarioCharacterAnimationSpeed() asm("_shenmue_s2_event_SetScenarioCharacterAnimationSpeed");
void Event_GetScenarioCharacterAnimationFrame() asm("_shenmue_s2_event_GetScenarioCharacterAnimationFrame");
void Event_mazeInit() asm("_shenmue_s2_event_mazeInit");
void Event_ApplyMapModelTransforms() asm("_shenmue_s2_event_ApplyMapModelTransforms");
void Event_SetScenarioCharacterAnimationFrame() asm("_shenmue_s2_event_SetScenarioCharacterAnimationFrame");
void Event_MapModelSlotCacheUtil() asm("_shenmue_s2_event_MapModelSlotCacheUtil");
void Event_ExchangeLegacyModelColour() asm("_shenmue_s2_event_ExchangeLegacyModelColour");
void Event_GetSetFightActorByte() asm("_shenmue_s2_event_GetSetFightActorByte");
void Event_GetSetFightActorFloat() asm("_shenmue_s2_event_GetSetFightActorFloat");
#if !SHENMUE_S2_GCC295
void Event_SetMoneyRelatedUIElement_0() asm("_shenmue_s2_event_SetMoneyRelatedUIElement_0");
#endif
void Event_adfsSetCameraIdxForChara() asm("_shenmue_s2_event_adfsSetCameraIdxForChara");
void Event_RequestMotionPositionTransition() asm("_shenmue_s2_event_RequestMotionPositionTransition");
void Event_Queue_task_scnchg_1() asm("_shenmue_s2_event_Queue_task_scnchg_1");
void Event_QueueExtraTelop() asm("_shenmue_s2_event_QueueExtraTelop");
void Event_LoadSoundProgramWithoutSelectedRecord() asm("_shenmue_s2_event_LoadSoundProgramWithoutSelectedRecord");
void Event_SetAreaFogParams() asm("_shenmue_s2_event_SetAreaFogParams");
void Event_GetMazeTerrainField() asm("_shenmue_s2_event_GetMazeTerrainField");
void Event_SelectMazeTerrainField() asm("_shenmue_s2_event_SelectMazeTerrainField");
void Event_SetMazeTargetCharacter() asm("_shenmue_s2_event_SetMazeTargetCharacter");
void Event_mazeCheckInsideQuad() asm("_shenmue_s2_event_mazeCheckInsideQuad");
void Event_GetMazeUnitAuthoredName() asm("_shenmue_s2_event_GetMazeUnitAuthoredName");
void Event_GetMazeObjectPosition() asm("_shenmue_s2_event_GetMazeObjectPosition");
void Event_GetMazeObjectYaw() asm("_shenmue_s2_event_GetMazeObjectYaw");
void Event_GetMazeObjectData() asm("_shenmue_s2_event_GetMazeObjectData");
void Event_EV_mazeUtil() asm("_shenmue_s2_event_EV_mazeUtil");
void Event_EV_FBQTE_Util() asm("_shenmue_s2_event_EV_FBQTE_Util");
void Event_ryoIsCurrentScenarioFlagSatisfied() asm("_shenmue_s2_event_ryoIsCurrentScenarioFlagSatisfied");
void Event_ControlFightLoadSprites() asm("_shenmue_s2_event_ControlFightLoadSprites");
void Event_ExecuteCleanupFuncForAreaWithCachedScene_0() asm("_shenmue_s2_event_ExecuteCleanupFuncForAreaWithCachedScene_0");
void Event_mapSetupLighting() asm("_shenmue_s2_event_mapSetupLighting");
void Event_RequestTitleMenu() asm("_shenmue_s2_event_RequestTitleMenu");
void Event_btlSetCharaFlagBatch() asm("_shenmue_s2_event_btlSetCharaFlagBatch");
void Event_GetMazeObjectCount() asm("_shenmue_s2_event_GetMazeObjectCount");
void Event_FindMazeObjectNearCharacter() asm("_shenmue_s2_event_FindMazeObjectNearCharacter");
void Event_FindMazeObjectNearPosition() asm("_shenmue_s2_event_FindMazeObjectNearPosition");
void Event_GetMazeObjectTransform() asm("_shenmue_s2_event_GetMazeObjectTransform");
void Event_GetMazeObjectIndices() asm("_shenmue_s2_event_GetMazeObjectIndices");
void Event_Author_SetPlacementMatrix() asm("_shenmue_s2_event_Author_SetPlacementMatrix");
void Event_CheckIfCharaIsInRadiusOf() asm("_shenmue_s2_event_CheckIfCharaIsInRadiusOf");
void Event_EV_CheckIfCharaIsInRadiusOf_0() asm("_shenmue_s2_event_EV_CheckIfCharaIsInRadiusOf_0");
void Event_Shenmue_ApplyTranslationRotationScaleXYZ_ToCharaByID() asm("_shenmue_s2_event_Shenmue_ApplyTranslationRotationScaleXYZ_ToCharaByID");
void Event_UnknownScenarioCharacterAttachmentA() asm("_shenmue_s2_event_UnknownScenarioCharacterAttachmentA");
#if !SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void Event_AnimateMoneyAmount() asm("_shenmue_s2_event_AnimateMoneyAmount");
#endif
void Event_InitiateCleanupForSceneChara() asm("_shenmue_s2_event_InitiateCleanupForSceneChara");
void Event_ApplyCharacterVertexLighting() asm("_shenmue_s2_event_ApplyCharacterVertexLighting");
void Event_mazeSetTerrainDrawEnabled() asm("_shenmue_s2_event_mazeSetTerrainDrawEnabled");
void Event_TelCode_Enqueue() asm("_shenmue_s2_event_TelCode_Enqueue");
void Event_EV_GetScreenFilmIsNotShowing() asm("_shenmue_s2_event_EV_GetScreenFilmIsNotShowing");
void Event_UpdateTelephoneState() asm("_shenmue_s2_event_UpdateTelephoneState");
void Event_SetMazeTimeParameters() asm("_shenmue_s2_event_SetMazeTimeParameters");
void Event_e0527_EVT_Auth_UpdateGameDateTime() asm("_shenmue_s2_event_e0527_EVT_Auth_UpdateGameDateTime");
void Event_mazeFindIndexForCurrentDistanceForMazeFile() asm("_shenmue_s2_event_mazeFindIndexForCurrentDistanceForMazeFile");
#if !SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
void Event_ReleaseNpcForRouteReloadAndStoreCount() asm("_shenmue_s2_event_ReleaseNpcForRouteReloadAndStoreCount");
#endif
void Event_ReleaseSmokeTextureResources() asm("_shenmue_s2_event_ReleaseSmokeTextureResources");
void Event_GetNpcAnimationState() asm("_shenmue_s2_event_GetNpcAnimationState");
void Event_ControlMazeFish() asm("_shenmue_s2_event_ControlMazeFish");
void Event_SetMazeFish() asm("_shenmue_s2_event_SetMazeFish");
extern std::byte Event_UnknownReservedEventData asm("_shenmue_s2_event_UnknownReservedEventData");
void Event_SetMazeUnitDrawDistance() asm("_shenmue_s2_event_SetMazeUnitDrawDistance");
}

namespace shenmue {
namespace s2 {

#if SHENMUE_S2_GCC295
std::int32_t vfResetInstructionMode(std::uint16_t motion);
std::int32_t EV_ReleaseNpcLockPreservingMotion(shen_name name);
#endif
#if SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void EV_SetCharacterMirrorPlane(const CharacterMirrorPlane *plane, const Vector3i *rotation);
#endif

// @verified - d
void EventSystemAlternateNullsub() {
}

// @verified - d
void EventSystemNullsub() {
}

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void EventDebugTextPositionNullsub(std::int32_t, std::int32_t) {
}

void EventDebugLogNullsub(const char *) {
}
#endif

#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
void EventApplyWaveformToMesh(void *mesh) {
    if (g_renderCallbackState)
        ApplyWaveformToMesh(mesh);
}

void EventApplyWaveformToNode(MT7Node *node) {
    if (g_renderCallbackState)
        ApplyWaveformToNode(node);
}

void EventApplyWaveformToModel(MT7ModelChunk *model) {
    if (g_renderCallbackState)
        ApplyWaveformToModel(model);
}

void EventApplyWaveReflectionToMesh(void *mesh) {
    if (g_renderCallbackState)
        ApplyWaveReflectionToMesh(mesh);
}

void EventApplyWaveReflectionToNode(MT7Node *node) {
    if (g_renderCallbackState)
        ApplyWaveReflectionToNode(node);
}

void EventApplyTexAnimUVs(void *mesh) {
    if (g_renderCallbackState)
        ApplyTexAnimUVs(mesh);
}

void EventRecursiveApplyTexAnimUVs(MT7Node *node) {
    if (g_renderCallbackState)
        RecursiveApplyTexAnimUVs(node);
}

void EventUpdateModelTextureCoordinates(MT7ModelChunk *model) {
    if (g_renderCallbackState)
        UpdateModelTextureCoordinates(model);
}
#endif

// @verified - d
void EventRuntimeNullsub() {
}

EventFunctionAddress g_eventFunctionTable[EVENT_FUNCTION_COUNT] __attribute__((section(".data.dc_event_functions"))) = {
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetSavedMinigameScore),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSavedMinigameScore),
    reinterpret_cast<EventFunctionAddress>(&HLib::HasActiveTaskCallback),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetTimeRelated),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetNpcNewLoadState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_NPC_NewLoadSw),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_ResetFreeTalkFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_CheckWarmStartNpcRoute),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_npcLockUnlock),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsNpcRouteLoadedOrVisible),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_ForceLoadNpc),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_npcFree),
#if SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMoneyRelatedUIElement),
#else
    reinterpret_cast<EventFunctionAddress>(&Event_SetMoneyRelatedUIElement),
#endif
    reinterpret_cast<EventFunctionAddress>(&Event_SetPersistentHelpIconState),
    reinterpret_cast<EventFunctionAddress>(&FinishLoading),
    reinterpret_cast<EventFunctionAddress>(&SetLoadingBusy),
    reinterpret_cast<EventFunctionAddress>(&filmCheckFadeTrackColour),
    reinterpret_cast<EventFunctionAddress>(&SetScreenFilmFade),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::dbgPrintEventMessage),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ctrlStopSubtitles),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_scenQueueLoad),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenSetTaskFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::dynaReadEvaluate),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetPlayerStats),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPlayerStat),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMapControlStatusFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenGetCurrentDateTime),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetCurrentDateTimeTo),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenQueueChangeModuleAndScene),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::HasSavedAreaJumpLocation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_ApplyTranslationClockVisibility),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetCanDoAreaJumpTo),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetAreaJumpPlacementByte),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetAreaJumpPlacementByte),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetAreaJumpPlacementFloat),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetAreaJumpPlacementFloat),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventAssertNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventAssertMessageNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::DebugLogToFileRemoved),
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDebugScreenTextPosition),
    reinterpret_cast<EventFunctionAddress>(&Event_DebugLogToScreen),
#else
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventDebugTextPositionNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventDebugLogNullsub),
#endif
    reinterpret_cast<EventFunctionAddress>(&Event_BeginPrimarySampleExecution),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenCopyCharaToGame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenGetCharaGameNode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPosRotForGame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateGameNodeFlags),
    reinterpret_cast<EventFunctionAddress>(&SetMinigameSeed),
    reinterpret_cast<EventFunctionAddress>(&IncrementMinigameRandFloat),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMapModelSlotTransform),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCurrentControlInput),
    reinterpret_cast<EventFunctionAddress>(&EVT_GetControllerInput),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetFovTransitionTo),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetRotationXYZ),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CameraControlNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetFarDistance),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetNearDistance),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetNpcRadius),
    reinterpret_cast<EventFunctionAddress>(&camCtrlGetFarDistance),
    reinterpret_cast<EventFunctionAddress>(&camCtrlGetNearDistance),
    reinterpret_cast<EventFunctionAddress>(&camCtrlGetNpcRadius),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EVS_LoopCamera),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlCheckIsEventCam),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::spliGetCurrentFrmCnt),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SeekAnimatedCameraSequence),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetCharaControllerFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FindFieldIntersectionHeight),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPlayerControlEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_setHoldStatesFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPlayerGameFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetCharacterMapEventRegionEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsCharacterMapEventRegionEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCharacterMapEventRegion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMapEventCallbacks),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioCharacterRadius),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioCharacterFlag40),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetNpcBatchCountOverride),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMapModelCommandRoutingEnabled),
    reinterpret_cast<EventFunctionAddress>(&GetMapModelCommandRoutingEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResumeParticleEffect),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SuspendParticleEffect),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FreeParticleEffect),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetParticleEffectVisibility),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetParticleEffectPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetParticleEffectVelocity),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetParticleEffectBirthRate),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetParticleEffectSize),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetParticleEffectInitialScale),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::TranslateParticleEffectParticles),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetParticleEffectColour),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CreateFallingParticleEffect),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CreateSmokeEffect),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSmokeEffectFalloff),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSmokeEffectFadeFactor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetStationarySmokeAlpha),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSmokeEffectRadialMotion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSmokeEffectSpread),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSmokeEffectPhaseRate),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSmokeEffectFalloffCurve),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResetLightEntry),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReinitializeLights),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LGHT_Parser_Internal),
    reinterpret_cast<EventFunctionAddress>(&UpdateGlobalLighting),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetLightEntryIndex),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLightEntryIndex),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLightFlagForIndex),
    reinterpret_cast<EventFunctionAddress>(&SetLightRuntimeColour),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLightSceneIntensity),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLightRange),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioCharacterDrawControl),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLightFalloff),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLightRuntimePosition),
    reinterpret_cast<EventFunctionAddress>(&SetLightSunDirection),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLightConeAngle),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLightGeometryEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetRankedLightLimit),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CheckIsArgEquZero),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::PushGlobalLightingProgram),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMapModelDataDefaultVertexShader),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReplaceScenarioImageModule),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AssignImageModuleParameters),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AssignLightProgram),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDefaultVSByIndex),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventRuntimeNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventRuntimeNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetReflectorBoardDefaultValues),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioReflectorBoardValues),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioReflectorBoardMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::QueueImmediateNextFadeTask),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_AT_SetPos),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioCharacterMotionTarget),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_GetCharaPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AttachScenarioCharacterPreservingPlacement),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AttachScenarioCharacter),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResetScenarioCharacterAttachment),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioCharacterInversePlacement),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioCharacterInverseChildPlacement),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_AT_SetAngY),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetScenarioCharacterEulerAngles),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AT_SetLocalBaseChara),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SCEN_FindChar_Wrapper),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_scenApplyPosOrRotToPartOf),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_authSceneCtrl),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetAuthorTableFile),
    reinterpret_cast<EventFunctionAddress>(&Queue_ST_WaitSubTitle),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ST_FadeInSubTitle),
    reinterpret_cast<EventFunctionAddress>(&ST_FadeOutSubTitle),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::sndLoadSceneMap),
    reinterpret_cast<EventFunctionAddress>(&Event_EV_LoadAudio),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ProcessAicaCommand),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::Loop3DSoundEffect),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::Queue_ST_LoadTitleFadeIn),
    reinterpret_cast<EventFunctionAddress>(&ST_LoadTitleFade),
    reinterpret_cast<EventFunctionAddress>(&SetupControlSpeakAndUI),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenGetCtrlSpeakIconFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetNumBet),
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMoneyRelatedUIElementCopy),
#else
    reinterpret_cast<EventFunctionAddress>(&Event_SetMoneyRelatedUIElementAlternative),
#endif
    reinterpret_cast<EventFunctionAddress>(&GetShouldRenderIcons),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenSetClockAndCompassRenderTo),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_EventSetUpHelpIcon_0),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CheckHelpIcon),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfSetMoveInstructionConfiguration),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_GetShenmueFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_stepSetFlags),
    reinterpret_cast<EventFunctionAddress>(&CreateEventCharacter),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsScenarioCharacterDisplayEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_EnableCharacterDisplay),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_DisableCharacterDisplay),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioCharacterKillMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_ToggleCharacterFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_EnsureCharacterDraw),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsScenarioCharacterActive),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::DoesScenarioCharacterExist),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetCharacterAlphaEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioCharacterTransparency),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetMotionworkScale3),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetCharacterImageSelection),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenStartFGST),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenInitFightData),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::PublishFightRespawn),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfmQueueFightStart),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsFightActive),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetBtlStatus),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfCopyPosFromEntity),
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&Event_j_vfUpdateFlagsFor),
#else
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfUpdateFlagsFor),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFightRuntime),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::btlGetCharaFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfGetElapsedSeconds),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFightFrame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFightStateFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::check_dead_status),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetActiveFightModeFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ctrlGetCharaByName),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::TurnScenarioCharacterTowardPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenMotionworkUtil),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenFindMotionwork),
    reinterpret_cast<EventFunctionAddress>(&SetCharaTargetTransformOffset),
    reinterpret_cast<EventFunctionAddress>(&mtwkSetEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkIsEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReadMotiFromDirectory),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::DeleteMotion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetRigBoneId),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetAnimationId),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMotionFrameCount),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkRequestMotion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetTrackedRootMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetTransitionFramesRemaining),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkCopyRegionTimes),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetSplitFrame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetFrame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetEndFrame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetSpeed),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetRequestedRootMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetFrameTime),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetLayerFrameRange),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetLayerLoopStartTime),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetRegionEvalTime),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetLayerEndFrame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetSpeed),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetParentBoneWrapper),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetExtraFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetRegionFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkCopyTransition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkUpdateWithPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkRequestTargetFacing),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ConfigureScenarioNodeMotion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsScenarioNodeMotionFinished),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::StopScenarioNodeMotion),
    reinterpret_cast<EventFunctionAddress>(&Event_figpAssignModeFor),
    reinterpret_cast<EventFunctionAddress>(&Event_figpSetFlagsBlendForBlur),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::figpLoadBlurModelFor),
    reinterpret_cast<EventFunctionAddress>(&Event_figpSetFlagModesFor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateVOBJ),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageDefinitionSetMotion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageDefinitionAddHitbox),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ToggleVOBJArrayIndex),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageDefinitionSetHitResponse),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageDefinitionSetAttachment),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageDefinitionAddContactMask),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfAllocateVOBJ),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageObjectSetBrokenModel),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageObjectAssignPosXYZ),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageObjectAssignRotXYZ),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageObjectAssignMotFlags),
    reinterpret_cast<EventFunctionAddress>(&Event_vfStageObjectAssignMotFlagsAlternative),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfInitializeStageObjectHitboxes),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageObjectReset),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageObjectAssignVelocityXYZ),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetShowQteFlagForButtonType),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCurrentQteStatus),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_FreeAuthorPak),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_PlayDialogue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::cvsHasValidConverseData),
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&StopConversationBuffers),
#else
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenCvsCtrlFree),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_pakUtils),
    reinterpret_cast<EventFunctionAddress>(&Event_BeginSecondarySampleExecution),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_GetPlayerFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetPlayerFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LoadAreaFunc_Wrapper_0),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenFreeEvent),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenFreeEventByIndex),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetAreaSlotName),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenGetAreaSlotByName),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ExecuteAreaMainFunction),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ExecuteCurrentAreaMainFunction),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetSquaredDistanceXZ),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetSquaredEuclideanDistance),
    reinterpret_cast<EventFunctionAddress>(&CalculatePlanarDistanceBetweenPoints),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetEuclideanDistance),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetRandomNumberInRange),
    reinterpret_cast<EventFunctionAddress>(&shenGetRandomInt32),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenApplyTransRot),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::InverseFixedAtan2),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ryoNotBusy),
    reinterpret_cast<EventFunctionAddress>(&ProcessDebugInputNullsub),
    reinterpret_cast<EventFunctionAddress>(&AddInventoryItem),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RemoveInventoryItem),
    reinterpret_cast<EventFunctionAddress>(&GetItemState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GiveItemOf),
    reinterpret_cast<EventFunctionAddress>(&HLib::EnqueueTaskWithoutParameter),
    reinterpret_cast<EventFunctionAddress>(&HLib::EnqueueTaskWithoutParameterWrapper),
    reinterpret_cast<EventFunctionAddress>(&HLib::QueueTaskAfterCurrentTask),
    reinterpret_cast<EventFunctionAddress>(&HLib::DestroyCurrentTask),
    reinterpret_cast<EventFunctionAddress>(&HLib::GetTaskParameter),
    reinterpret_cast<EventFunctionAddress>(&HLib::DestroyTaskInternal),
    reinterpret_cast<EventFunctionAddress>(&HLib::SetCurrentTaskTo),
    reinterpret_cast<EventFunctionAddress>(&HLib::SetupTaskDelay),
    reinterpret_cast<EventFunctionAddress>(&HLib::EnqueueTaskWithParameter),
    reinterpret_cast<EventFunctionAddress>(&HLib::PauseTaskRangeExecution),
    reinterpret_cast<EventFunctionAddress>(&HLib::UnpauseTaskEnqueue),
    reinterpret_cast<EventFunctionAddress>(&HLib::SetupTimedTask),
    reinterpret_cast<EventFunctionAddress>(&HLib::ResolveDeferredCallback),
    reinterpret_cast<EventFunctionAddress>(&HLib::DestroyCurrentEventTask),
    reinterpret_cast<EventFunctionAddress>(&HLib::DestroyTask),
    reinterpret_cast<EventFunctionAddress>(&HLib::GetCurrentTask),
    reinterpret_cast<EventFunctionAddress>(&HLib::AssignCallbackForTask),
    reinterpret_cast<EventFunctionAddress>(&HLib::SetCurrentTaskData),
    reinterpret_cast<EventFunctionAddress>(&HLib::GetCurrentParentTask),
    reinterpret_cast<EventFunctionAddress>(&HLib::GetCurrentTaskData),
    reinterpret_cast<EventFunctionAddress>(&HLib::FreeCurrentTaskData),
    reinterpret_cast<EventFunctionAddress>(&HLib::MarkCurrentTaskForCleanup),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::HLib::EV_HLKillOtherHierarchyTask),
    reinterpret_cast<EventFunctionAddress>(&TestCharaPositionWithinRange),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ComputeAngle),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventRuntimeNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventRuntimeNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventRuntimeNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventRuntimeNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventRuntimeNullsub),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::vfmDispatchControl),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCurrentBgm),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfStageObjectRestartMotion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenGetCurrentSbt),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCurrentSoundSceneIndex),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFightOutcomeMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFightResult),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SuspendFight),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::SetFightFrame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetWeatherUpdateEnabledTo),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetWeatherUpdateEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateWeather),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FreeWAIR),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RefreshWeatherForCurrentTime),
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&vfResetInstructionMode),
#else
    reinterpret_cast<EventFunctionAddress>(&vfmaGetTaskParam),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ExchangeMapModelEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetOccupancyForThisFieldSegment),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::flddSetPointFlagOnGrid),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetBoneTarget),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkLatchBoneTarget),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSleepActionIcon),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetSleepActionIconResult),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCharacterFaceCacheIndex),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseCharacterFaceCache),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetCharacterFaceParameters),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetCharacterFaceSecondaryParameters),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ApplyCharacterHandPoseCommand),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetHighModelXYZ),
    reinterpret_cast<EventFunctionAddress>(&Event_imgmGetPosXYZ),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ApplyCharacterHandRotation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLowQualityHands),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResetCachedFacialModels),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::hndlSetFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ScenarioSoundNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetupHandPoseScript),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetupHandIdlePoseCallback),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetHandShapeFor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::hmdlSetFlagsFor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::hmdlSetPoseFor),
    reinterpret_cast<EventFunctionAddress>(&Event_getSpecialBonePos),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetEyeToChara),
    reinterpret_cast<EventFunctionAddress>(static_cast<void (*)(std::int32_t, std::int32_t)>(&SetPlayerCashOrMoney)),
    reinterpret_cast<EventFunctionAddress>(&CalculateFixedSine),
    reinterpret_cast<EventFunctionAddress>(&CalculateFixedCosine),
    reinterpret_cast<EventFunctionAddress>(&FixedAngleTangent),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenProjectToScreen),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFogRed),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFogRed),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFogGreen),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFogGreen),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFogBlue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFogBlue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFogDistance),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFogColour),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReinitFogTasks),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFogEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LoadFogDefinition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlGetNextCamPos),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlGetTargetPosition),
    reinterpret_cast<EventFunctionAddress>(&DrawPIN),
#if SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetCharacterMirrorPlane),
#else
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetCharacterMirrorPlane),
#endif
    reinterpret_cast<EventFunctionAddress>(&EV_SetMapModelAlternateTraversalEnabled),
    reinterpret_cast<EventFunctionAddress>(&Event_FindChunkInCurrentMapInfo),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_wthrApplyRainGroups),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ConfigureWeatherVolume),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::Weather_LoadWCCPEntries),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseWeatherVolumeGroup),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetWeatherVolumeGroupEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetWeatherVolumeEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LoadGauge),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFightGaugeVisible),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateDualFightGauge),
    reinterpret_cast<EventFunctionAddress>(&Event_SetWeatherInstruction),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocatePeriodicBattleDialogue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition2),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition3),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition5),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition6),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition7),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateMotionBattleDialogue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition9),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FreeBattleDialogue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::BeginFightDialogueRetirement),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SuspendBattleDialogue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResumeBattleDialogue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::Queue_FLAG_CheckTask),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenUpdatePlayerDataFlags),
    reinterpret_cast<EventFunctionAddress>(&shenUpdateFlagEvaluation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::QueueBattleDialogue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition10),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition11),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition12),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetBattleDialogueOccurrences),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetBattleDialogueCompletions),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetQteButtonState),
    reinterpret_cast<EventFunctionAddress>(&TransformScenarioDirection),
    reinterpret_cast<EventFunctionAddress>(&GetVector3DotProduct),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfSetFightControlFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::OpenMemoFromNotebookMenu),
    reinterpret_cast<EventFunctionAddress>(&IsItemSelectable),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlToggleSmoothing),
    reinterpret_cast<EventFunctionAddress>(&shenSetTimeSimulationTo),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::TranslateLightDefinition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkCopyBoneTransform),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetBonePosition),
    reinterpret_cast<EventFunctionAddress>(static_cast<bool (*)(std::uint16_t, std::int32_t, float, ::shenmue::Vector3 *)>(&::shenmue::s2::SampleNativeMotionRoot)),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SampleNativeMotionRootAndRotation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::charaSetDisplayEnabledFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetMotionScaleFactor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetScaleTo),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetScaleToAndRecalcFov),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::PrepareNpcAllFromArray),
    reinterpret_cast<EventFunctionAddress>(&Filepath_Gen),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetSoundSequenceSceneCount),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMoveLearningEntry),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNewEwzoTypeForMoveLearned),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetNativeChunkSizeField),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LoadCurrentPakBinary),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCurrentPakBinarySize),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetUseEnvFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetUnknownField),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FieldDebugNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetupImageModule),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetHighModelAndFaceFlagsForChara),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFacialMouthExpression),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsFacialReplacementSelected),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SelectCharacterFacialNode),
    reinterpret_cast<EventFunctionAddress>(&SetAllMapFieldDepthSlotsEnabled),
    reinterpret_cast<EventFunctionAddress>(&GetMapFieldDepthSlotEnabled),
    reinterpret_cast<EventFunctionAddress>(&SetMapFieldDepthSlotEnabled),
    reinterpret_cast<EventFunctionAddress>(&GetMapModelGridCullingEnabled),
    reinterpret_cast<EventFunctionAddress>(&SetMapModelGridCullingEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetAreaTableEntry),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioCharacterType),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::LoadBlurModelForCharacter),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::OpenPAWNShop),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsPAWNShopOpen),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ClosePAWNShop),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetPawnSaleResult),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CommitPawnSale),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_vfBattleUtil),
    reinterpret_cast<EventFunctionAddress>(&GetMapModelReaderMask),
    reinterpret_cast<EventFunctionAddress>(&HasMapModelReader),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::MoveObjectToPosFromThisScene),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateMaterialSoundHandle),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ExecuteMaterialSoundHandleCommand),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FreeMaterialSoundHandle),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateMaterialSoundEffectPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::spmSetSampleEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::spmSetSecondarySampleEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GenerateFFT),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FillFftDistance),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ApplyFft),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GenerateDistanceFalloff),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GenerateDistanceKernel),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FillFftKernel),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FinalizeFft),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetWaveLighting),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::BuildWaveLightingTable),
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    reinterpret_cast<EventFunctionAddress>(&EventApplyWaveformToMesh),
    reinterpret_cast<EventFunctionAddress>(&EventApplyWaveformToNode),
    reinterpret_cast<EventFunctionAddress>(&EventApplyWaveformToModel),
#else
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::ApplyWaveformToMesh),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ApplyWaveformToNode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ApplyWaveformToModel),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::dc::sdk::SetMT7VertexColourType),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMapModelRoot),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetInterpolatedWeatherValues),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition15),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition13),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::AssignFightDialogueCallback),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkGetBoneTargetStepLimit),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetBoneTargetStepLimit),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CaptureMotionSnapshot),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseMotionSnapshot),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RestoreMotionSnapshot),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RestoreMotionSnapshotPlacement),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenPlayAudioWithFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSoundListenerUsesCamera),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::qteBattleUtil),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::Execute3DSoundCommand),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::PlayFootstepForNode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FindMaterialSoundBank),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ExecuteAicaBankCommand),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::nlSetTexanimUV),
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    reinterpret_cast<EventFunctionAddress>(&EventApplyTexAnimUVs),
    reinterpret_cast<EventFunctionAddress>(&EventRecursiveApplyTexAnimUVs),
    reinterpret_cast<EventFunctionAddress>(&EventUpdateModelTextureCoordinates),
#else
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ApplyTexAnimUVs),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RecursiveApplyTexAnimUVs),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateModelTextureCoordinates),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::qronSetFloorDescriptor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMagicRoomFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AttachMapLightingPlacement),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateWeatherForMinute),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFacialBlinkDelay),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFaceFlagsForChara),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AT_SetEyeCtrl),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_WeatherEffectUtil_Impl),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EnsureWeatherFixcRegistered),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::Weather_FreeActiveFIXC),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetIsSkySetup),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LoadAirTextures),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateReactionBattleDialogue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition16),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AllocateBattleDialogueCondition17),
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    reinterpret_cast<EventFunctionAddress>(&EventApplyWaveReflectionToMesh),
    reinterpret_cast<EventFunctionAddress>(&EventApplyWaveReflectionToNode),
#else
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::ApplyWaveReflectionToMesh),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::ApplyWaveReflectionToNode),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetBattleDialogueFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlUtil),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetMapLightingPlacementEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPropSlotTransform),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RaycastInWorldGrid),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::transformIntersectionResult),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::toggleOsagFlags),
    reinterpret_cast<EventFunctionAddress>(&Vector3::NormalizeInPlace),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ComputeNormalizedAngleRatio),
    reinterpret_cast<EventFunctionAddress>(&ComputeVectorAlignmentRotation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FindNearestRayIntersection),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::npcGetCanInteract),
#if SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNpcScriptRouteFlag),
#else
    reinterpret_cast<EventFunctionAddress>(&Event_SetNpcFlag),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::StartNpcScriptAreaRoute),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNpcScriptRouteSpeed),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ClaimDoor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseDoor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetNpcDoorAnimation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ComputeDoorIngress),
    reinterpret_cast<EventFunctionAddress>(static_cast<std::int32_t (*)(std::int32_t, ::shenmue::shen_name, std::int32_t)>(&::shenmue::s2::BeginDoorAnimation)),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDoorSubjectCallback),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetDoorSubjectCallback),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::AssignAnimatedFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateTempHourMinTimeScale),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_AssignLightParams),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNpcRouteMotionState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SampleNpcRouteNodeWindow),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetControllerEventWork),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::FindWaterSurfaceHeight),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCurrentWeather),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::InitializeNpcMovement),
    reinterpret_cast<EventFunctionAddress>(static_cast<std::int32_t (*)(const char *, const char *, void *, std::uint32_t)>(&::shenmue::s2::shenLoadFile)),
    reinterpret_cast<EventFunctionAddress>(static_cast<void *(*)(const char *, const char *, ::shenmue::shen_name)>(&::shenmue::s2::shenLoadFile)),
    reinterpret_cast<EventFunctionAddress>(&HLib::FreeTaskData),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::NpcWait),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SaveNpcDateTime),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::npcAdvanceTime),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ActivatePartyCompanion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ptycCharaUnlock),
    reinterpret_cast<EventFunctionAddress>(&DeactivatePartyCompanion),
    reinterpret_cast<EventFunctionAddress>(&PTYCUtils),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_spmBeginSampleExecute),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::spmFadeOut),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::sndSaveSceneState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::sndRestoreSceneState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::Handcuffs_Attach),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::cuffsSetFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventRuntimeNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventRuntimeNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetNextPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetTargetPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetRotation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlGetRotationXform),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetRotationCallback),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetQronNextStream),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetQronTemporaryFloorHeight),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::qronSetFloor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::qronRepositionPlayerForFloor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_npcUpdateFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_npcUnknownFunc),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetNpcScriptRouteCompletion),
#if SHENMUE_S2_GCC295 || !defined(SHENMUE_TARGET_S2_DC_EU)
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_npcStreamOrLoadHuman),
#else
    reinterpret_cast<EventFunctionAddress>(&Event_npcStreamOrLoadHuman),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseGauge),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::vfAddGeneratorPoint),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CreateSplashEffect),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ToggleFlagOnFieldEntity),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDisplayFlagForProp),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::HasPropCharacterZeroUpperSignature),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::TestScriptCameraSplineCollision),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetUpdateCallback),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetPerspective),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlGetPerspective),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ToggleStreetFighterUI),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::StopNpcScriptRoute),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlHandleContextSwitch),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetTargetChara),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetSplineShouldRebuildRotTo),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LoadHandPoseBank),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseHandPoseBank),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::doorPlayRigidMotion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlGetRot),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CreateFireEffect),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFireFalloffScalar),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFirePalette),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFireFalloff),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetIkTargetPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNewWindPhaseAndSpeed),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SyncWindWithWDATWeatherState),
    reinterpret_cast<EventFunctionAddress>(&matrix_stack::GetMatrix),
    reinterpret_cast<EventFunctionAddress>(&matrix_stack::LoadMatrix),
    reinterpret_cast<EventFunctionAddress>(&matrix_stack::GetTranslation),
    reinterpret_cast<EventFunctionAddress>(&SetCurrentMatrixTranslation),
    reinterpret_cast<EventFunctionAddress>(&matrix_stack::UnitCurrentMatrix),
    reinterpret_cast<EventFunctionAddress>(&AddCurrentMatrix),
    reinterpret_cast<EventFunctionAddress>(&SubtractCurrentMatrix),
    reinterpret_cast<EventFunctionAddress>(&Matrix4x4::MultiplyWithPrePassMatrix),
    reinterpret_cast<EventFunctionAddress>(&MultiplyCurrentMatrixFromRight),
    reinterpret_cast<EventFunctionAddress>(&matrix_stack::InvertMatrix),
    reinterpret_cast<EventFunctionAddress>(&Matrix4x4::NormalizeAndSetTransformMatrix),
    reinterpret_cast<EventFunctionAddress>(&Matrix4x4::InvertRigidTransform),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::Matrix4x4::Scale),
    reinterpret_cast<EventFunctionAddress>(&Matrix4x4::TransformPoint),
    reinterpret_cast<EventFunctionAddress>(&Matrix4x4::Transform),
    reinterpret_cast<EventFunctionAddress>(&Matrix4x4_ApplyAngleRotationToVector),
    reinterpret_cast<EventFunctionAddress>(&Matrix4x4::RotateAroundX_Wrapper),
    reinterpret_cast<EventFunctionAddress>(&Matrix4x4::RotateAroundY_Wrapper),
    reinterpret_cast<EventFunctionAddress>(&Matrix4x4::RotateAroundZ_Wrapper),
    reinterpret_cast<EventFunctionAddress>(&matrix_stack::TranslateVector),
    reinterpret_cast<EventFunctionAddress>(&RetrieveSearchFlagFromPtr),
    reinterpret_cast<EventFunctionAddress>(&PopCurrentMatrix),
    reinterpret_cast<EventFunctionAddress>(&matrix_stack::Matrix4x4_Push),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCurrentElevatorFloor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsElevatorFloorValid),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetElevatorTransform),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RequestElevatorFloor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::BeginElevatorTravel),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ArriveAndOpenElevator),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CloseAndResumeElevator),
    reinterpret_cast<EventFunctionAddress>(&Event_SetScenarioCharacterAnimation),
    reinterpret_cast<EventFunctionAddress>(&Event_IsScenarioCharacterAnimationPaused),
    reinterpret_cast<EventFunctionAddress>(&Event_SetScenarioCharacterAnimationFlags),
    reinterpret_cast<EventFunctionAddress>(&Event_SetScenarioCharacterAnimationSpeed),
    reinterpret_cast<EventFunctionAddress>(&Event_GetScenarioCharacterAnimationFrame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mazeInit),
    reinterpret_cast<EventFunctionAddress>(&shenIsGamePaused),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::UpdateFloatingSurfaceModels),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNaviDisplayOverride),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventSystemNullsub),
    reinterpret_cast<EventFunctionAddress>(&Event_SetScenarioCharacterAnimationFrame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCharacterHand),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EventSystemAlternateNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::PauseConversation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetConversationPaused),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::npcSetAreaName),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LcdmSelectMessage),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LcdmInit),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::lcdmRenderButtonCommands),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDoorAreaCleanupCallback),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::drGetCurrentAuthorId),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDoorSubjectEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::MapModelSlotCacheUtil),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ExchangeLegacyModelColour),
    reinterpret_cast<EventFunctionAddress>(&HLib::AllocateTaskData),
    reinterpret_cast<EventFunctionAddress>(&HLib::AllocateStaticOrDynamicBlock),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ConversationResultNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ConversationNullsubA),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ConversationNullsubB),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ConversationStateNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetStreetFightProgress),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetStreetFightProgress),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AddStreetFightProgress),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetSetFightActorByte),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetSetFightActorFloat),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RetireIconInputSlot),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::scenCvsCtrlFree),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::WSCN_LoadWeatherData),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::WSCN_DeleteWeatherData),
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMoneyRelatedUIElement_0Wrapper),
#else
    reinterpret_cast<EventFunctionAddress>(&Event_SetMoneyRelatedUIElement_0),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::InitializeMT7Model),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPlanetLayerParameter),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetPlanetLayerParameter),
    reinterpret_cast<EventFunctionAddress>(&Event_adfsSetCameraIdxForChara),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RemoveConversationSpeakerAlias),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetWeatherCloudOrSkyColour),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetCloudAndSkyColour),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetPlanetLayerColour),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetPlanetLayerColours_Impl),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::srchSetTargetEnabled),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateSingleFightGauge),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetPawnSalePrice),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetPawnAvailableSaleModes),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkRequestPositionTransition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::stepEvaluateFlagStepRange),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::QueueQronElevatorSceneChange),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::QueueExtraTelop),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::StartScenarioFreeTalkRecord),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::StopScenarioFreeTalkRecord),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenCheckIsBusy),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMapModelVertexShaderType),
    reinterpret_cast<EventFunctionAddress>(&Event_LoadSoundProgramWithoutSelectedRecord),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FindAuthor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::plymIsInterpolationActive),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::plymAdvanceTime),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::plymGetAreaExitState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLightRootPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetLightRootPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CLMD),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetAreaFogParams),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::StartShowScreenOfId),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSceneInfos),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetBattleDataConfig),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetConverseDataForChara),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMazeUnitCount),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMazeRoadCount),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FindCharacterNearestMazeFirstBlockRoad),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCharacterMazeUnitIndex),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMazeUnitAuthoredName),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMazeUnitPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMazeUnitYaw),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMazeRoadYaw),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMazeRoadPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::clmdUtil),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenGetMinutesUntilNextFrameMinute),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_FBQTE_Util),
    reinterpret_cast<EventFunctionAddress>(&ryoIsCurrentScenarioFlagSatisfied),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReadMotionPropsFromDirectory),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::DeleteMotionProps),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::srchSetTarget),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::srchClearTarget),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetupLightConfig),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDefaultVS),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFightGaugeLayout),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetCharacterAlpha),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetCharacterAlpha),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsScenarioBusy),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ControlFightLoadSprites),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_LoadNPCTable),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ExecuteCleanupFuncForAreaWithCachedScene),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ExecuteDoorAreaCleanup),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::QueueFightAdviceControl),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPawnSaleTransition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::srchGetTargetName),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::srchReset),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mapSetupLighting),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_SetCinemaBarVisibility),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateItemStateFlags),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::RequestTitleMenu),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ConsumeItemMenuRequest),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetScenarioFollowCharacter),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFightActorParameterBytes),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EnterDoorSubscene),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetCurrentElevatorFloor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMazeMarkerCount),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FindCharacterMazeMarkerWithinRadius),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FindMazeMarkerWithinRadius),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mazeGetMarkerPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMazeMarkerRouteCoordinates),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::spmFadeInBank),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::spmFadeOutBank),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetAuthorCameraPlacement),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::plymIsSearchBlocked),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CopyScenarioNodeMotionTimes),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetHelpIconState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsCharacterWithinMazeMarkerRadius),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsPositionWithinMazeMarkerRadius),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::doorLoopRigidMotion),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetFightModeFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFightModeFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetOsageMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LeaveDoorSubscene),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFireAlpha),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetClothFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AttachFireEffect),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFirePosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFireInstanceAlpha),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AttachFireInstance),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFireInstanceSize),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetNormalTriggerMapping),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetS2ControlMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::cvsFindVoiceDataFor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenToggleAreaFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CountNpcLiveStreams),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CreateLegacyHudText),
    reinterpret_cast<EventFunctionAddress>(&ApplyTranslationRotationScaleXYZToCharaByID),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenSetFreeQuestInactive),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetElevatorIndicatorFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetElevatorDisplayMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenGetSleepScheduleFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ScenarioConversationResultNullsub),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CancelSelectorMemo),
    reinterpret_cast<EventFunctionAddress>(&DrawScenarioModelChild),
#if SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AnimateMoneyAmount),
#else
    reinterpret_cast<EventFunctionAddress>(&Event_AnimateMoneyAmount),
#endif
    reinterpret_cast<EventFunctionAddress>(&flddPushIntersectionFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsWithinRadiusFromVector3PolyIntersectTest),
    reinterpret_cast<EventFunctionAddress>(&TransformAgainstIntersectionResult),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::QueueMagicRoom),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPluralControlFor),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::camCtrlSetNextCamRot),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenUpdatePlanetByLayer),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPropVector3),
    reinterpret_cast<EventFunctionAddress>(&InitiateCleanupForSceneChara),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CopyLightRuntimeEntry),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ApplyCharacterGeometryLighting),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResetCharacterGeometryLighting),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMazeTerrainDrawEnabled),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::EnqueueTelephoneCord),
    reinterpret_cast<EventFunctionAddress>(&Event_EV_GetScreenFilmIsNotShowing),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::CleanupTelephoneCord),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetWeatherLightManager),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSunDirectionVector),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::srchSetLookMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mtwkSetReactFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResetMazeHourAnimation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMazeHourAnimationFrame),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetHandRegionXYZWithFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenScheduleFlagCallback),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::npcSetCycleTimeLimitExpiry),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FindNearestMazeRoad),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::emuSetNextState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::shenIsCurfewSceneChange),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetQeDoorSceneState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::PrepareNpcRouteReload),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsNpcRouteReloadPrepared),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseNpcForRouteReload),
#if SHENMUE_S2_GCC295 || !defined(SHENMUE_TARGET_S2_DC_EU)
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseNpcForRouteReloadAndStoreCount),
#else
    reinterpret_cast<EventFunctionAddress>(&Event_ReleaseNpcForRouteReloadAndStoreCount),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::InitializeDropParticles),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseDropParticles),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSmokePosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetSmokeParameter),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNpcRouteControlHold),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SelectMagicRoomForPlayer),
    reinterpret_cast<EventFunctionAddress>(&shenmue::s2::navPlaceMarker),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::srchRequestLockonExit),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CheckMediatedDoublePress),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::LeaveMagicRoom),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ComputeSecondsSince1980),
    reinterpret_cast<EventFunctionAddress>(&IncrementDateTimeBySeconds),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResetWeatherOverrideState),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::TransformScenarioMotionBonePose),
    reinterpret_cast<EventFunctionAddress>(static_cast<std::int32_t (*)(const TextureChunk *, std::int32_t *)>(&::shenmue::s2::LoadTextureChunks)),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AdjustScreenAspectRatio),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::DrawLegacySpritePacket),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFixoAlphaPropagation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::CreateCenteredWindowTextSurface),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetupUIElement),
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&shenGetIsPlayerInMenu),
#else
    reinterpret_cast<EventFunctionAddress>(&GetParentMenu),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::UpdateSelectedItemStateFlag),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsModeBitActive),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetPlanetLayerOffset),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResetPlanetLayerOffset),
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&ReleaseNamedTexture_Wrapper),
#else
    reinterpret_cast<EventFunctionAddress>(&ReleaseNamedTexture),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::InitializeMazeFishPath),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::DrawMazeFish),
#else
    reinterpret_cast<EventFunctionAddress>(&ReleaseNamedTexture_Wrapper),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::InitializeMazeFishPath),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMazeFish),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::omakeSelection),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMGOTOSIDAMA),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMGOTOSIDAMA),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetMazeUnitDrawDistance),
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetOmakeVideoCount),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetOmakeVideoCount),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AddLightPriority),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::InitializeMazeNavigationTrail),
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&flddToggleFlag),
#else
    reinterpret_cast<EventFunctionAddress>(&flddPushIntersectionFlag),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::Queue_OP_StaffRoll),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNpcRouteYaw),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNpcColdResetMode),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetLoadingPhaseFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetLoadingPhaseFlags),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::InitializeShipSpray),
    reinterpret_cast<EventFunctionAddress>(static_cast<void (*)(const Vector3 &)>(&::shenmue::s2::AssignShipSprayPosition)),
    reinterpret_cast<EventFunctionAddress>(static_cast<void (*)(const Vector3 *)>(&::shenmue::s2::AssignShipSprayLocalPosition)),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AssignShipSprayYaw),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::HIKI_Enqueue),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AssignHikiPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AssignHikiLocalPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AssignHikiRotation),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AssignHikiYaw),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ResetAllNpcRouteStates),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::ReleaseNpcScriptRouteOwner),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::srchHasActiveLockonTarget),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mazeSetCurrentRefCount),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::mazeGetCurrentRefCount),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::npcStartPlayEntityAtPos),
    reinterpret_cast<EventFunctionAddress>(static_cast<void (*)(std::int32_t, std::int32_t, std::int32_t)>(&::shenmue::s2::SetPlayerCashOrMoney)),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetChildObjectFlagByIndex),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::AssignMapFacialClip),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::IsMainIconInputAdmitted),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_ReleaseLoadTitleFade),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::FindOSAG),
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&EV_ReleaseNpcLockPreservingMotion),
#else
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::StopNpcFollowingMotionForEvent),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFireCameraOffset),
#if SHENMUE_S2_GCC295
    reinterpret_cast<EventFunctionAddress>(&SetFireInstanceCameraOffset),
#else
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetFireInstanceAlpha),
#endif
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetMagicRoomState3),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetNewNpcBatchCountOverride),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::EV_ChangeToMovieTask),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetShipSprayFadeRate),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::InitializeDakuSpray),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDakuSprayPosition),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDakuSpraySize),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::SetDakuSprayColour),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::RegisterNpcFlags),
#if defined(SHENMUE_TARGET_S2_DC_EU)
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetGameLanguage),
    reinterpret_cast<EventFunctionAddress>(&::shenmue::s2::GetRenderCallbackState),
#endif
#endif
};

} // namespace s2
} // namespace shenmue

#endif
