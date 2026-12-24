#include "s2/scenario_control_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <cstring>
#include "s2/frame_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/conversation_dc.hpp"
#include "s2/input_dc.hpp"
#include "s2/npc_data_dc.hpp"
#include "s2/scenario_dc.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/scenario_flags_dc.hpp"
#include "s2/player_control_state_dc.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/pad_control_dc.hpp"
#include "s2/scene_assets_dc.hpp"
#include "s2/startup_assets_dc.hpp"
#include "s2/model_dc.hpp"
#include "s2/scenario_character_query_dc.hpp"
#include "s2/clear_record_dc.hpp"
#include "s2/story_state.hpp"
#include "s2/date_time.hpp"
#include "s2/ui_state_dc.hpp"
#include "s2/scenario_actions_dc.hpp"
#include "s2/author_control_state_dc.hpp"
#include "s2/camera_dc.hpp"
#include "s2/character_pose_dc.hpp"
#include "s2/character_yaw_dc.hpp"
#include "s2/debug_screen_dc.hpp"
#include "s2/event_character_model_dc.hpp"
#include "s2/face_controller_dc.hpp"
#include "s2/field_query_dc.hpp"
#include "s2/math.hpp"
#include "s2/motion_work_dc.hpp"
#include "s2/npc_area_route.hpp"
#include "s2/player_movement_dc.hpp"
#include "s2/player_readiness_dc.hpp"
#include "s2/party_companion.hpp"
#include "s2/item_selection_queries_dc.hpp"
#include "s2/screen_film_dc.hpp"
#include "s2/search_runtime_dc.hpp"
#include "common/native_sqrt.hpp"
#include "platform/dc/matrix.hpp"
#include <cmath>
#endif
#include "s2/scenario_talk_dc.hpp"
#include "s2/map_region_dc.hpp"
#include "s2/scenario_scnt.hpp"
#include "shenmue.h"
#include "s2/player_stats_dc.hpp"
#include "s2/game_system_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/camera_conversation_dc.hpp"
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/hand_dc.hpp"
#include "s2/object_xforms.hpp"
#include "s2/player_ground_state_dc.hpp"
#include "s2/sound_program.hpp"
#endif
#include "s2/calendar_dc.hpp"
#include "s2/search_dc.hpp"
#include "s2/conversation_playback_dc.hpp"
#include "s2/help_icon_dc.hpp"
#include "s2/map_event_character_dc.hpp"
#include "s2/map_region_data_dc.hpp"
#include "s2/scene_state_dc.hpp"
#include "s2/door_state_dc.hpp"
#include "platform/dc/runtime_arithmetic.hpp"
#include "s2/character_placement_dc.hpp"
#include "s2/player_config_dc.hpp"
#include "s2/player_model_dc.hpp"
#include "s2/button_mediation_dc.hpp"
#include "s2/speak_icon_setup_dc.hpp"
#include "s2/speak_icon_state_dc.hpp"
#include "s2/search_commands_dc.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/party_companion.hpp"
#include "s2/character_alpha_dc.hpp"
#include "s2/character_components_dc.hpp"
#include "s2/character_control_dc.hpp"
#include "s2/character_control_constructor_dc.hpp"
#include "s2/door_control_dc.hpp"
#include "s2/string_utility.hpp"
#include "s2/maze_dc.hpp"
#include "s2/qron_dc.hpp"
#include "s2/field_event_dc.hpp"
#include <cfloat>
#include "s2/conversation_fade_dc.hpp"
#include <cri_adxt.h>
#include "s2/sound_table_dc.hpp"
#include <sg_xpt.h>
#include <cri_adxf.h>
#include "s2/particle_effects.hpp"
#include "s2/ship_spray.hpp"
#include "s2/hiki.hpp"
#include "s2/event_character_state_dc.hpp"
#include "s2/reflector_board_dc.hpp"
#include "s2/event_vector_dc.hpp"
#include "s2/lighting_dc.hpp"
#include "s2/moves_scroll.hpp"
#include "platform/dc/mt7.hpp"
#include "s2/flag_data.hpp"
#include "s2/inventory_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/flag_context_dc.hpp"
#endif
#include "s2/fight_blur_dc.hpp"
#include "s2/game_save_area.hpp"
#include "s2/hlib.hpp"
#include "s2/system_modules_dc.hpp"
#include "s2/screen_film.hpp"
#include "s2/texture_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/save_screen_state_dc.hpp"
#include <cstdarg>
#include <cstdio>
#endif
#include "s2/cold_archive_dc.hpp"
#include "s2/scene_data.hpp"

namespace shenmue {
namespace s2 {

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#define SCENARIO_AUTHOR_CONTROL_ACTIVE (plymIsAuthorTargetActive())
#else
#define SCENARIO_AUTHOR_CONTROL_ACTIVE (static_cast<bool>((g_scenarioEventContext->flags >> ScenarioAuthorControlBit) & 1U))
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
struct ScenarioChoiceCandidate {
    std::int16_t id;
    std::int8_t rank, priority;
    const std::byte *target;
};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
struct ScenarioCharacterAction {
    shen_name name;
    std::int32_t action;
};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint8_t GetParentMenu();

std::uint8_t UpdateSelectorMemo();

ConversationBuffer *PlaySpeakerDialogue(const char *code, shen_name speaker);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
ConversationBuffer *PlaySpeakerDialogue(const char *code, shen_name speaker, const char *subtitleText);
void speakSetFlagTo(std::uint16_t timeout);
#endif

std::int32_t RequestScenarioNpcSceneRoute(shen_name name, shen_name area);

bool QueryNpcAreaSceneCheck(shen_name name, shen_name area);

bool npcExists(shen_name name);

std::uint32_t SetPlayerSpecialMode(std::int32_t mode);
#endif

const std::byte *FindScenarioConversationRoot(ScenarioFreeTalkCharacter *record, std::int32_t step);

std::int32_t ScenarioCharacterIsRyo(shen_name name);

void FreeTalkCharacterUpdateNullsub(Character *, void *);

void FreeTalkCharacterCleanup(Character *character, void *payload);

ScenarioFreeTalkCharacter *FindScenarioFreeTalkCharacter(shen_name character);

shen_name *GetScenarioFreeTalkParticipants(shen_name name);

void ReadFreeTalk();

void scenUpdateFreeTalkInteraction();

FreeTalkRegistration *srchEvaluateSearchTarget();

void scenActivateCandidate(FreeTalkRegistration *candidate);

std::int32_t IsScenarioNpcFollowingPlayer(shen_name name);
static std::int32_t EvaluateScenarioSearchGeometry(FreeTalkRegistration *candidate, Vector3 *position, float *distance, std::int16_t *yaw);

void InterruptScenarioFreeTalkRecord(ScenarioFreeTalkCharacter *record);

bool IsScenarioActiveRecordIdle();

void FlushScenarioActionQueue();

std::int32_t AllocateScenarioActionQueue(shen_name name);

std::int32_t WriteScenarioActionQueue(std::uint32_t index, const void *input, std::uint32_t size);

bool CanActivateScenarioCandidate();

std::int32_t IsScenarioBusy();

void scenUpdateCandidateAvailability();

void ExpandFreeTalkRecord(const std::byte *source, ScenarioFreeTalkCharacter *record);

std::int32_t VisitScntBranch(const std::byte *target);

void ResetScntBranchHistory();

void scenExecuteRecord(ScenarioFreeTalkCharacter *record);

const std::byte *scenExecuteChoiceOpcode(ScenarioFreeTalkCharacter *record, const std::byte *cursor, std::int32_t *stop);

static void scenStepRecordProgram(ScenarioFreeTalkCharacter *record);

void CaptureScenarioTalkInput();

void ReleaseScenarioTalkInput();

void ConsumeScenarioCameraRestoreRequest();

void RequestScenarioCameraRestore();

void BeginScenarioPlayerPresentation();

void EndScenarioPlayerPresentation(std::int32_t mode);

void ApplyScenarioFaceLook(std::uint32_t command);

void UpdateGameplayFlags();

void EV_SetPlayerFlag(PlayerFlagWriteMode mode, std::int32_t flag, std::int32_t value);

const std::byte *DecodeScntExpression(const std::byte *cursor, ScenarioFreeTalkCharacter *record);

void ResetScenarioInteractionState();

void scenProcessCharacterActionQueue();

static void FaceScenarioParticipantsForward();

static void QueueScenarioParticipantTurn(std::int32_t action);

static void TurnScenarioParticipantToward(std::int32_t slot);

static void ReleaseScenarioParticipantLook(shen_name name);

static void LookAtScenarioRecordLocation(std::int32_t action, shen_name name);

static void SetScenarioPlayerLookTarget(const Vector3 *position, std::int32_t mode);

static void RequestScenarioLookRelease(shen_name name);

static void EndScenarioLocationLook(std::int32_t action, shen_name name);

static void SetScenarioLetterMotion(shen_name name, std::int8_t show);

static void AcknowledgeScenarioPlayer(shen_name name);

static void AcknowledgeScenarioLookRelease(shen_name name);

static void HideScenarioLetter();

static void RetireScenarioTalkParticipants(shen_name name);

static void SelectScenarioActionParticipants(shen_name name);

static void TurnScenarioPlayerTowardSpeaker();

static void CaptureScenarioSpeakerPose();

void SolveRyoMatrix(shen_name origin, shen_name other, std::int32_t yaw, Vector3 *result);

void SpawnMoveScroll();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void InitializeObject(MT7Node *root);
#endif

void SetModePerCurrentStep(std::int32_t mode);

void RebuildScenarioEventObjectMapNames();

void InitializeFrameVars();

void GameSys_Callback(void *);

bool GetInternalFlag(std::int32_t flag);

bool GetStoryFlag(std::int32_t flag);

std::uint8_t GetScenarioByteStat(std::int32_t index);

void InitializeFrameVars();

void GameSys_Callback(void *);

bool GetInternalFlag(std::int32_t flag);

bool GetStoryFlag(std::int32_t flag);

std::uint8_t GetScenarioByteStat(std::int32_t index);

void InitializeFrameVars();

void GameSys_Callback(void *);

bool GetInternalFlag(std::int32_t flag);

bool GetStoryFlag(std::int32_t flag);

std::uint8_t GetScenarioByteStat(std::int32_t index);

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)
std::int32_t GetShenmueFlag(std::int32_t flag);
#endif

void InitializeFrameVars();

void GameSys_Callback(void *);

bool GetInternalFlag(std::int32_t flag);

bool GetStoryFlag(std::int32_t flag);

std::uint8_t GetScenarioByteStat(std::int32_t index);

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)
std::int32_t GetShenmueFlag(std::int32_t flag);
#endif

void RecordScenarioTalkGroup(std::int32_t index);

void RecordRecentScenarioTalk(std::int32_t index);

std::int32_t GetPlayerStats(std::int32_t index);

void InitializeFrameVars();

void GameSys_Callback(void *);

bool GetInternalFlag(std::int32_t flag);

bool GetStoryFlag(std::int32_t flag);

std::uint8_t GetScenarioByteStat(std::int32_t index);

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)
std::int32_t GetShenmueFlag(std::int32_t flag);
#endif

void RecordScenarioTalkGroup(std::int32_t index);

void RecordRecentScenarioTalk(std::int32_t index);

std::int32_t GetPlayerStats(std::int32_t index);

void InitializeFrameVars();

std::int32_t GetShenmue1SaveAreaId(shen_name areaId);

void GameSys_Callback(void *);

Character *ctrlGetScenarioChara(shen_name name);

bool GetInternalFlag(std::int32_t flag);

bool GetStoryFlag(std::int32_t flag);

std::uint8_t GetScenarioByteStat(std::int32_t index);

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)
std::int32_t GetShenmueFlag(std::int32_t flag);
#endif

void RecordScenarioTalkGroup(std::int32_t index);

void RecordRecentScenarioTalk(std::int32_t index);

std::int32_t GetPlayerStats(std::int32_t index);

void InitializeFrameVars();

std::int32_t GetShenmue1SaveAreaId(shen_name areaId);

void GameSys_Callback(void *);

extern void *g_scenarioFlagNotificationJingle;

Vector3 *plymUpdatePlayerSearchLocation(Vector3 *position);

FreeTalkRegistration *g_freeTalkRegistrations;

FreeTalkRegistration *g_freeTalkFreeRegistrations;

shen_name g_freeTalkVisibleCharacters[8];

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t g_scenarioQueuedFaceLooks[8];
#endif

std::int32_t g_freeTalkVisibleCharacterCount;

ScenarioFreeTalkCharacter g_residentFreeTalkCharacters[16];

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
FreeTalkCharacterState g_savedFreeTalkStates[kSavedFreeTalkStateCount];
#endif

ScenarioEventContextPrefix *g_scenarioEventContext;

std::int32_t g_scenarioSubtitleHoldFrames;

ScenarioActionQueue *scenarioActionQueueStorage;

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t g_scenarioGameplayFlags[10];
#else
ScenarioGameplayFlagState g_scenarioGameplayFlags;
#endif

void *g_scenarioFlagNotificationJingle;

std::int32_t g_scenarioFlagNotificationPending, g_scenarioFlagNotificationFrames = 0;
#if SHENMUE_IS_DC && SHENMUE_IS_S2
extern const std::int32_t retainedScenarioTalkCount = 32;
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
FreeTalkCharacterState g_savedFreeTalkStates[kSavedFreeTalkStateCount] = {};
#endif

std::int32_t g_scenarioFlagNotificationShown;

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t scenarioGameplayFlagsInitialized = 0, scenarioGameplayFlagsDay = 0, scenarioGameplayFlagsStep = 0;
#endif

shen_name g_mapRegionNames[6];

std::int32_t g_scntExpressionResult;

static const std::byte *scntBranchTargets[100] = {};

static std::int32_t scntBranchCount = 0;

static std::int32_t scntBranchRepeated = 0;

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static float scenarioLineLetterFrames = 4.0f, scenarioLineBaseFrames = 15.0f;
#endif

std::int32_t g_currentShenmue1SaveAreaId = 0;

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static ScenarioEventContextStorage g_scenarioEventStorage = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t g_scenarioFreeTalkPhase;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
shen_name g_scenarioCharacterAdmissionNames[kScenarioAdmissionCount];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
Vector3 g_scenarioAdmissionPositions[kScenarioAdmissionPositionCount];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t g_scenarioSelectionCount;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t g_scenarioLineStartTicks;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
ScenarioDialogueCue g_scenarioDialogueCues[kScenarioDialogueCueCount];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t g_scenarioActionQueueId = 0, g_scenarioAcknowledgementQueueId = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
ConversationBuffer *g_scenarioCurrentDialogue;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t g_scenarioRetainedState94c = 0, g_scenarioRetainedState950 = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t g_scenarioLookTargetActive = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t g_scenarioRetainedLookTarget;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t g_scenarioTalkAreaActive;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t g_scenarioFaceForwardMode, g_scenarioFacingCommandsIssued, g_scenarioPlayerFacingIssued, g_scenarioNpcFacingIssued,
    g_scenarioSuppressPlayerFacing, g_scenarioSuppressNpcFacing;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint32_t g_scenarioPlayerLookTargetPending;
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t g_scenarioTalkPromptResumed = 0, g_scenarioFollowPromptShown = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const std::byte *g_externalFreeTalkRecords = 0, *g_extraFreeTalkRecord = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void AllocateFIXO(Character *character);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
PadControlEntry *BindPadControlEntry(PadControlEntry *entry);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void EndConversationCameraStream();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static Vector3 scenarioSearchPlayerPosition = {}, scenarioSearchFocusPosition = {}, scenarioSearchLockonPosition = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t scenarioSearchPlayerYaw = 0, scenarioSearchHasLockonPosition = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
MT7Node *g_scenarioStepModels[7];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t g_scenarioSelectedFollowFlag;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void RestoreConversationCamera();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
ConversationDialogueRecord g_scenarioCameraRecords[24];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::uint16_t scenarioChoiceIds[5] = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int8_t scenarioChoiceRanks[5] = {}, scenarioChoiceGroups[5] = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static const std::byte *scenarioChoiceTargets[6] = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static ScenarioChoiceCandidate scenarioLinkedChoices[100] = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t scenarioPromptFrames = 0, scenarioLineHoldFrames = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static float scenarioLineTimeOffset = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::uint32_t scenarioLinePauseTicks = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
extern std::int32_t g_scenarioTalkPromptResumed, g_scenarioFollowPromptShown;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void EndConversationCameraStream();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void ActivateConversationCameraStream(const ConversationDialogueRecord *records);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t camCtrlHoldConversationShot(std::int32_t held);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void ResumeConversationCamera();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::uint32_t scenarioInitialHandPose[57] = {0x7cfU, 0xff4aU, 0xed86U, 0x666U, 0xb4U, 0xf6c3U, 0x222U, 0xfccfU, 0xd26U, 0x0U, 0xfd2aU, 0xd1caU, 0x0U,
    0xfd2aU, 0xc0b8U, 0x0U, 0x0U, 0xeaacU, 0x0U, 0x0U, 0xfd2aU, 0x0U, 0x0U, 0xdde0U, 0x0U, 0x0U, 0xb99cU, 0x0U, 0xfe94U, 0xdd2bU, 0x0U, 0x0U, 0xff4aU, 0x0U,
    0x2d9U, 0xd99bU, 0x0U, 0xfe95U, 0xc0baU, 0x0U, 0xfddeU, 0xdbc0U, 0x0U, 0x0U, 0x0U, 0x0U, 0x0U, 0xdc72U, 0x0U, 0x667U, 0xc2daU, 0x0U, 0xb7U, 0xe7d6U,
    0xfa50U, 0xff4aU, 0xfbbcU};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t camCtrlSetConversationLookTarget(const Vector3 *position);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::uint32_t scenarioHardBusy = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static FreeTalkRegistration g_freeTalkRegistrationPool[kFreeTalkRegistrationCount] = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::uint32_t scenarioSuspendedLineTicks = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t scenarioMeshCount = 0, scenarioTaggedMesh = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
shen_name g_scenarioActionParticipants[8], g_scenarioRetainedParticipants[10];
const Vector3 *g_scenarioLookLocation;
Vector3 g_scenarioSpeakerPosition, g_scenarioPlayerPosition;
std::int32_t g_scenarioParticipantMotionIds[8], g_scenarioParticipantWorldYaws[8], g_scenarioParticipantEntityYaws[8];
std::uint8_t g_scenarioActionSystemRecord, g_scenarioRyoAcknowledged, g_scenarioRetainedTalkByte, g_scenarioLookActive, g_scenarioTurnPending[10];
std::uint8_t g_scenarioLookAcknowledged, g_scenarioLookReleasePending[8], g_scenarioLookReleaseRequested, g_scenarioLookLocationPending;
std::uint8_t g_scenarioParticipantTurnIssued[10], g_scenarioPlayerTurnPending, g_scenarioLetterShowPending, g_scenarioLetterHidePending;
std::uint8_t g_scenarioLetterVisible;
std::int8_t g_scenarioParticipantFacing[8];
std::uint8_t g_scenarioFaceForwardPending;
shen_name g_scenarioTurnSource, g_scenarioTurnTarget, g_scenarioLookReleaseNames[8], g_scenarioLookReleaseCharacter, g_scenarioPlayerTurnTarget;
shen_name g_scenarioTurnTargets[10], g_scenarioTurnSources[10], g_scenarioActionCharacter, g_scenarioPreviousPlayerTurnTarget;
std::uint8_t g_scenarioParticipantFlags[8], g_scenarioSpeakerPoseCaptured;
std::int32_t g_scenarioLastTurnAction;
float g_scenarioSpeakerHeadHeight, g_scenarioSpeakerChestHeight;
std::uint8_t g_scenarioLookTargetReleased;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int8_t g_scenarioLookCameraState = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t g_scenarioParticipantFaceLooks[8] = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
Vector3 g_scenarioDefaultLookLocation = {0, 0, 0};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t scenarioPlayerTurnAround = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int8_t scenarioLookReleaseFrames = 0, scenarioLookLocationFrames = 0, scenarioLetterFrames = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int8_t scenarioPlayerTurnFrames = 0, scenarioPlayerTurnFrameLimit = -1;
#endif

namespace {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t supportIptCurrent;
#endif

} // namespace

namespace {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t supportMetricsPage = 0;
#endif
#if defined(SHENMUE_TARGET_S2_DC_US)
std::int32_t supportMoneyDigit = 0;
#endif

} // namespace

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t g_scenarioTransientState[5];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint8_t g_scenarioTalkOccurrences[512] = {};
#endif

std::byte *g_systemTalkData = 0;

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t gameSysActivityFlags, supportIptMaximum, supportIptMinimum;
#else
std::uint32_t gameSysActivityFlags, gameSysUnusedColour = 0;
#endif

std::int32_t gameSysActivityCounters[5];

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t currentDebugMenuPage, inputSuppressionFrames;
#else
std::int32_t gameSysUnusedState = 0, currentDebugMenuPage = 0, inputSuppressionFrames = 0;
#endif

// @verified - d
void InitializeScenarioActionQueues(void *storage) {
    scenarioActionQueueStorage = static_cast<ScenarioActionQueue *>(storage);
    for (std::int32_t index = 0; index < 2; ++index)
        static_cast<ScenarioActionQueue *>(storage)[index].name = 0;
}

// @verified - d
bool scenIsInArea(shen_name name) {
    if (name == g_currentMap || name == drGetCurrentAuthorId())
        return true;
    for (std::int32_t region = 0; region < 6; ++region)
        if (name == g_mapRegionNames[region])
            return true;
    return false;
}

// @verified - d
bool ResolveCurrentMapOperand(std::uint32_t index) {
    return index >= sizeof(scenarioMapOperandNames) / sizeof(scenarioMapOperandNames[0]) ? false : scenIsInArea(scenarioMapOperandNames[index]);
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
shen_name GetMapOperandName(std::uint32_t index) {
    if (index < sizeof(scenarioMapOperandNames) / sizeof(scenarioMapOperandNames[0]))
        return scenarioMapOperandNames[index];
    return SHEN_NAME4('?', '?', '?', '?');
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ResetScenarioGlobals() {
    g_scenarioFlagNotificationPending = 0;
    g_scenarioFlagNotificationShown = 0;
    g_scenarioEventContext = 0;
    g_scenarioFreeTalkPhase = 0;
    std::memset(g_savedFreeTalkStates, 0, sizeof(g_savedFreeTalkStates));
    g_scenarioRetainedState94c = g_scenarioRetainedState950 = 0;
    g_scenarioSubtitleHoldFrames = 0;
    g_scenarioLookTargetActive = 0;
    g_scenarioRetainedLookTarget = -1;
}
#endif

#if SHENMUE_S2_GCC295
extern const char scenarioInvalidFlagError[] = "SCNF: %d is not a flag\n";
extern const char scenarioGlobalFlagRangeError[] __attribute__((aligned(4))) = "SCNF: GFLG%d is out of range\n";
extern const char scenarioFlagRangeError[] __attribute__((aligned(4))) = "SCNF: FLG%d is out of range\n";
extern const char scenarioCounterRangeError[] __attribute__((aligned(4))) = "SCNF: CNT%d is out of range\n";
#endif

static const char scenarioMiscDirectory[] = "misc";
static const char scenarioSystemTalkFile[] = "systalk.bin";
static const char scenarioMemoJingle[] = "JINGURU03";
static const char scenarioActTalkFile[] __attribute__((aligned(4))) = "freetlk0.bin";
static const char scenarioFreeTalkFile[] __attribute__((aligned(4))) = "freetalk.bin";

// @verified - d
std::byte *LoadSystemTalk() {
    std::byte *const data = static_cast<std::byte *>(shenLoadFile(&scenarioMiscDirectory[0], &scenarioSystemTalkFile[0], SYSTEM_TALK_STORAGE));
    g_systemTalkData = data;
    return data;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
const std::int16_t scenarioCompletionFacialClip[4] = {0, 4, -1, 0};
Character *ResolveScenarioTalkCharacter(shen_name name);

static void ResetScenarioCharacterFacialClip(Character *character) {
    AssignFacialClip(character, scenarioCompletionFacialClip);
}

static void FinishScenarioSubtitles() {
    if ((g_scenarioEventContext->flags >> ScenarioSubtitlesPreparedBit) & 1U) {
        scenDestroySubtitles(g_scenarioEventContext->scenarioTask);
        g_scenarioEventContext->flags &= ~ScenarioSubtitlesPrepared;
    }
    if (g_scenarioEventContext->pendingFaceCharacter) {
        Character *const character = ResolveScenarioTalkCharacter(g_scenarioEventContext->pendingFaceCharacter);
        if (character)
            ResetScenarioCharacterFacialClip(character);
        g_scenarioEventContext->pendingFaceCharacter = shen_name();
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void scenUpdateFreeTalkRuntime(ScenarioEventContextPrefix *context) {
    if (!context || g_scenarioEventContext != context)
        return;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    g_scenarioTalkPromptResumed = 0;
#endif
    g_scenarioFollowPromptShown = 0;
    scenarioHardBusy = 0;
    switch (g_scenarioFreeTalkPhase) {
    case 0:
        ResetScenarioInteractionState();
        ReadFreeTalk();
        SpawnMoveScroll();
        g_scenarioFreeTalkPhase = 1;
        break;
    case 1:
        reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->pendingCharacter = shen_name();
        RebuildScenarioEventObjectMapNames();
        scenUpdateFreeTalkInteraction();
        scenProcessCharacterActionQueue();
        UpdateGameplayFlags();
        if (reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->pendingCharacter) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if ((g_scenarioEventContext->flags >> ScenarioSubtitlesPreparedBit) & 1U) {
                scenDestroySubtitles(g_scenarioEventContext->scenarioTask);
                g_scenarioEventContext->flags &= ~ScenarioSubtitlesPrepared;
            }
#else
            FinishScenarioSubtitles();
#endif
            EndScenarioPlayerPresentation(0);
            ConsumeScenarioCameraRestoreRequest();
            ReleaseScenarioTalkInput();
        }
        break;
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (g_scenarioSubtitleHoldFrames > 0) {
        if (g_scenarioSubtitleHoldFrames > 5 && (g_inputBuffer[0].pressedPriority & 0x200U))
            g_scenarioSubtitleHoldFrames = 5;
        if (--g_scenarioSubtitleHoldFrames < 1)
            scenDestroySubtitles(g_scenarioEventContext->scenarioTask);
    }
#endif
    Vector3 center = {};
    if (g_scenarioTalkAreaActive)
        g_scenarioTalkAreaActive = npcSetAreaName(SCENARIO_TALK_AREA, &center, 0.0f, 0);
    if ((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        Character *const character = ctrlGetScenarioChara(g_scenarioEventContext->activeCharacter);
#endif
        plymUpdatePlayerSearchLocation(&center);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        g_scenarioTalkAreaActive = npcSetAreaName(SCENARIO_TALK_AREA, &center, 0.5f, 1);
#else
        float radius = 1.0f;
        if (character) {
            Vector3 delta;
            GetCharacterWorldPosition(character, &delta);
            delta.x -= center.x;
            delta.y -= center.y;
            delta.z -= center.z;
            center.x += delta.x * 0.5f;
            center.y += delta.y * 0.5f;
            center.z += delta.z * 0.5f;
            radius = std::sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) * 0.5f + 0.5f;
        }
        g_scenarioTalkAreaActive = npcSetAreaName(SCENARIO_TALK_AREA, &center, radius, 1);
#endif
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
ScenarioEventContextPrefix *InitializeScenarioEventContext(HLib::Task *task) {
    std::int32_t index;
    g_scenarioEventContext = &g_scenarioEventStorage.prefix;
    std::memset(&g_scenarioEventStorage, 0, sizeof(g_scenarioEventStorage));
    g_scenarioEventContext->scenarioTask = task;
    g_scenarioEventContext->freeTalkCharacter = 0;
    g_freeTalkFreeRegistrations = g_freeTalkRegistrationPool;
    g_freeTalkRegistrations = 0;
    std::memset(g_freeTalkRegistrationPool, 0, sizeof(g_freeTalkRegistrationPool));
    for (index = 0; index < static_cast<std::int32_t>(kFreeTalkRegistrationCount) - 1; ++index)
        g_freeTalkRegistrationPool[index].next = &g_freeTalkRegistrationPool[index + 1];
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    for (index = 0; index < static_cast<std::int32_t>(kSavedFreeTalkStateCount); ++index) {
        g_savedFreeTalkStates[index].stateBits.restart = 1;
        g_savedFreeTalkStates[index].stateBits.active = 0;
        g_savedFreeTalkStates[index].stateBits.followPrompt = 0;
        g_savedFreeTalkStates[index].stateBits.completed = 0;
    }
#endif
    g_scenarioFlagNotificationJingle = 0;
    g_scenarioFreeTalkPhase = 0;
    for (index = 0; index < static_cast<std::int32_t>(kScenarioAdmissionCount); ++index)
        g_scenarioCharacterAdmissionNames[index] = shen_name();
    g_freeTalkVisibleCharacters[0] = shen_name();
    g_freeTalkVisibleCharacters[1] = shen_name();
    g_freeTalkVisibleCharacters[2] = shen_name();
    g_freeTalkVisibleCharacters[3] = shen_name();
    g_freeTalkVisibleCharacters[4] = shen_name();
    g_freeTalkVisibleCharacters[5] = shen_name();
    g_freeTalkVisibleCharacters[6] = shen_name();
    g_freeTalkVisibleCharacters[7] = shen_name();
    g_freeTalkVisibleCharacterCount = g_scenarioSelectionCount = 0;
    for (index = 0; index < static_cast<std::int32_t>(kScenarioDialogueCueCount); ++index) {
        g_scenarioDialogueCues[index].triggerTime =
            static_cast<float>(g_scenarioLineStartTicks - *reinterpret_cast<std::uint32_t *>(kFrameTimerCounterRegister)) / 12500000.0f;
        g_scenarioDialogueCues[index].payload = 0;
        g_scenarioDialogueCues[index].speaker = shen_name();
        g_scenarioDialogueCues[index].retained0c = 0;
    }
    g_scenarioActionQueueId = AllocateScenarioActionQueue(shen_name(SHEN_NAME4('S', 'C', 'N', 'A')));
    g_scenarioAcknowledgementQueueId = AllocateScenarioActionQueue(shen_name(SHEN_NAME4('S', 'C', 'N', 'F')));
    g_scenarioCurrentDialogue = 0;
    g_scenarioRetainedState94c = g_scenarioRetainedState950 = 0;
    g_scenarioSubtitleHoldFrames = 0;
    g_scenarioLookTargetActive = 0;
    g_scenarioRetainedLookTarget = -1;
    g_scenarioTalkAreaActive = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    g_scenarioTalkPromptResumed = 0;
#endif
    return g_scenarioEventContext;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ResetScenarioFreeTalkResumeFlags() {
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(kSavedFreeTalkStateCount); ++index) {
        g_savedFreeTalkStates[index].stateBits.restart = 1;
        g_savedFreeTalkStates[index].stateBits.active = 0;
        g_savedFreeTalkStates[index].stateBits.followPrompt = 0;
    }
}
#endif

static shen_name ResolveScenarioParticipant(shen_name name, const ScenarioFreeTalkCharacter *record) {
    if (name == shen_name(SHEN_NAME4('E', 'X', 'T', 'R')))
        name = record->name;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!record->savedStateIndex && !ScenarioCharacterIsRyo(name))
#else
    if (record->savedStateIndex < 1 && !ScenarioCharacterIsRyo(name))
#endif
        name = record->name;
    return name;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void CollectScenarioCandidateMesh(MT7Node *node) {
    if (node->mesh) {
        if (node->id == -67)
            scenarioTaggedMesh = scenarioMeshCount;
        ++scenarioMeshCount;
    }
    if (node->child)
        CollectScenarioCandidateMesh(node->child);
    if (node->sibling)
        CollectScenarioCandidateMesh(node->sibling);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static std::int32_t CollectScenarioCandidateMeshIndex(Character *character) {
    MT7Node *const model = character->model;
    scenarioTaggedMesh = scenarioMeshCount = 0;
    if (model)
        CollectScenarioCandidateMesh(model);
    return scenarioTaggedMesh;
}
#endif

// @verified - d
void AllocateScenarioFreeTalkCharacter(Character *character) {
    ScenarioFreeTalkCharacter *const component = static_cast<ScenarioFreeTalkCharacter *>(
        AllocateModelComponent(character, CHARACTER_FREE_TALK, sizeof(ScenarioFreeTalkCharacter), FreeTalkCharacterUpdateNullsub));
    if (component) {
        SetModelComponentCleanup(character, CHARACTER_FREE_TALK, FreeTalkCharacterCleanup);
        std::memset(static_cast<void *>(component), 0, sizeof(*component));
        component->state = &component->localState.saved;
    }
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool AttachScenarioFreeTalkCharacter(Character *character, const std::byte *source) {
    ScenarioFreeTalkCharacter *record = 0;
    bool result = false;
    shen_name name = shen_name();
    const std::byte *selected, *external, *maximumRoot;
    FreeTalkRegistration *registration, *candidate;
    std::int32_t step;
    if (character)
        name = scenGetCharaName(g_scenarioEventContext->scenarioTask, character);
    if (name) {
        record = static_cast<ScenarioFreeTalkCharacter *>(charFindComp(character, CHARACTER_FREE_TALK));
        if (record) {
            if (source) {
                const std::uint32_t token = *reinterpret_cast<const std::uint32_t *>(source);
                if (token == SHEN_NAME(SCNF))
                    selected = source + 0x10;
                else
                    selected = 0;
                if (g_externalFreeTalkRecords) {
                    for (external = g_externalFreeTalkRecords; *reinterpret_cast<const std::uint32_t *>(external);
                        external += reinterpret_cast<const std::uint32_t *>(external)[1])
                        if (name == *reinterpret_cast<const std::uint32_t *>(external)) {
                            selected = external;
                            break;
                        }
                }
                if (selected) {
                    ExpandFreeTalkRecord(selected, record);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    if (*reinterpret_cast<std::uint16_t *>(&record->savedStateIndex)) {
#else
                    if (record->savedStateIndex > 0) {
#endif
                        for (candidate = g_freeTalkRegistrations; candidate; candidate = candidate->next)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                            if (static_cast<std::uint16_t>(candidate->savedStateIndex) == static_cast<std::uint16_t>(record->savedStateIndex))
#else
                            if (candidate->savedStateIndex == record->savedStateIndex)
#endif
                                break;
                    } else {
                        record->name = name;
                        record->state = &record->localState.saved;
                    }
                    if (record->name == name)
                        result = true;
                }
            } else if (g_extraFreeTalkRecord) {
                ExpandFreeTalkRecord(g_extraFreeTalkRecord, record);
                record->name = name;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                record->savedStateIndex = 0;
#else
                record->savedStateIndex = -1;
#endif
                record->state = &record->localState.saved;
                result = true;
            }
        }
    }
    if (result) {
        registration = g_freeTalkFreeRegistrations;
        if (registration) {
            g_freeTalkFreeRegistrations = registration->next;
            registration->name = record->name;
            registration->savedStateIndex = record->savedStateIndex;
            registration->availability = 0;
            registration->searchState = 0;
            registration->distance = 0.0f;
            registration->meshIndex = CollectScenarioCandidateMeshIndex(character);
            registration->character = character;
            registration->motionWork = charFindMotionwork(character);
            registration->component = record;
            registration->previous = 0;
            registration->next = g_freeTalkRegistrations;
            if (g_freeTalkRegistrations)
                g_freeTalkRegistrations->previous = registration;
            record->localState.registration = g_freeTalkRegistrations = registration;
        } else
            result = false;
    }
    if (result) {
        step = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        record->localState.alternateRoot = 0;
        record->localState.defaultRoot = 0;
#else
        record->localState.defaultRoot = record->localState.alternateRoot = 0;
#endif
        maximumRoot = FindScenarioConversationRoot(record, 999999);
        record->localState.defaultRoot = FindScenarioConversationRoot(record, 0);
        if (record->localState.defaultRoot == maximumRoot)
            record->localState.defaultRoot = 0;
        if (!record->localState.defaultRoot) {
            step = 101000;
            record->localState.defaultRoot = FindScenarioConversationRoot(record, step);
            if (record->localState.defaultRoot == maximumRoot)
                record->localState.defaultRoot = 0;
        }
        if (record->localState.defaultRoot)
            record->localState.alternateRoot = FindScenarioConversationRoot(record, step);
        record->localState.requestedRoot = 0;
        record->localState.retainedRootState = 0;
    }
    return result;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void PauseScenarioLineClock(std::int32_t paused) {
    PauseConversationCameraClock(paused);
    if (paused)
        scenarioSuspendedLineTicks = *reinterpret_cast<std::uint32_t *>(kFrameTimerCounterRegister) - g_scenarioLineStartTicks;
    else
        g_scenarioLineStartTicks = *reinterpret_cast<std::uint32_t *>(kFrameTimerCounterRegister) - scenarioSuspendedLineTicks;
}
#endif

// @verified - d
const std::byte *FindScenarioConversationRoot(ScenarioFreeTalkCharacter *record, std::int32_t step) {
    const std::byte *cursor, *returnCursor, *result;
    std::int32_t hasDefault = step, operand, low;
    std::uint8_t opcode;
    std::int32_t previousStep = GetCurrentStep();
    SetSTEP(hasDefault);
    ResetScntBranchHistory();
    cursor = record->localState.defaultRoot;
    if (!cursor)
        cursor = record->script;
    hasDefault = record->localState.defaultRoot != 0;
    returnCursor = 0;
    do {
        result = 0;
    } while (0);
    while (cursor) {
        opcode = *cursor++;
        if (opcode < 0x80) {
            operand = ((opcode & 15) << 8) + *cursor++;
            switch (opcode & 0xf0) {
            case 0x00:
                break;
            case 0x10:
            case 0x20:
                result = cursor;
                break;
            case 0x30:
                break;
            case 0x40:
                if (!g_scntExpressionResult) {
                    if (operand & 0x800)
                        operand |= 0xfffff000;
                    cursor += operand;
                }
                break;
            case 0x50:
                if (operand & 0x800)
                    operand |= 0xfffff000;
                cursor += operand;
                if (VisitScntBranch(cursor)) {
                    result = 0;
                    cursor = 0;
                }
                break;
            case 0x60:
            case 0x70:
                break;
            }
        } else if (opcode < 0xe0) {
            low = opcode & 15;
            switch (opcode & 0xf0) {
            case 0x80:
                operand = *cursor++ << 8;
                operand += *cursor++;
                operand += low << 16;
                returnCursor = cursor;
                if (operand & 0x80000)
                    operand |= 0xfff00000;
                cursor += operand;
                break;
            case 0x90:
                result = cursor - 1;
                ++cursor;
                if (!hasDefault)
                    cursor = 0;
                break;
            case 0xa0:
                cursor += 2;
                break;
            case 0xb0:
                switch (low) {
                case 0:
                    cursor += 4;
                    break;
                case 1:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    ++cursor;
#else
                    record->commandState = *cursor++;
#endif
                    break;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                case 2:
                    if (result)
                        record->state->flags |= 0x20U;
                    break;
#endif
                }
                break;
            case 0xc0:
                ++cursor;
                break;
            case 0xd0:
                operand = *cursor++ << 8;
                operand += *cursor++;
                operand += low << 16;
                if (operand & 0x80000)
                    operand |= 0xfff00000;
                cursor += operand;
                if (VisitScntBranch(cursor)) {
                    result = 0;
                    cursor = 0;
                }
                break;
            }
        } else {
            switch (opcode) {
            case 0xe1:
            case 0xe2:
            case 0xe5:
                if (hasDefault)
                    result = cursor - 1;
                cursor = 0;
                break;
            case 0xe6:
                if (!hasDefault)
                    cursor = 0;
                break;
            case 0xf2:
                cursor += 3;
                if (!hasDefault)
                    cursor = 0;
                break;
            case 0xf0:
                cursor = DecodeScntExpression(cursor, record);
                break;
            case 0xe0:
            case 0xf5:
                cursor += 3;
                break;
            case 0xf9:
                if (returnCursor)
                    cursor = returnCursor;
                break;
            case 0xf1:
            case 0xf3:
            case 0xf4:
            case 0xfa:
            case 0xfb:
            case 0xfc:
            case 0xfd:
                break;
            default:
                result = 0;
                cursor = 0;
                break;
            }
        }
    }
    SetSTEP(previousStep);
    return result;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
bool IsScenarioFollowPromptAvailable() {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (GetCurrentStep() == 60000)
        return false;
    if (GetCurrentStep() == 70100)
        return false;
    if (GetCurrentStep() == 320000)
        return false;
#else
    if (EV_GetShenmueFlag(0x305))
        return false;
    if (EV_GetShenmueFlag(0x342))
        return false;
    if (EV_GetShenmueFlag(0x375))
        return false;
    if (EV_GetShenmueFlag(0x377))
        return false;
    if (EV_GetShenmueFlag(0x115))
        return false;
    if (!GetInternalFlag(0x544))
        return false;
#endif
    if (static_cast<std::int32_t>(GetCurrentStep()) > 39999 && static_cast<std::int32_t>(GetCurrentStep()) < 370000)
        return true;
    return false;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::byte *GetScenarioPersistentScratch() {
    return g_scenarioPersistentScratch;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SetNewScenarioTask(const std::byte *scnf) {
    g_scenarioEventContext->freeTalkData = scnf;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static inline std::uint8_t &ScenarioSpeakerLetter() {
    return reinterpret_cast<std::uint8_t *>(g_scenarioEventContext)[9];
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static inline std::uint8_t &ScenarioListenerLetter() {
    return reinterpret_cast<std::uint8_t *>(g_scenarioEventContext)[10];
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
struct ScenarioLineContext {
    std::byte retained00[0x14];
    ScenarioDialogueCue * SHENMUE_DC_PTR32 cueCursor;
    std::byte retained18[8];
    shen_name lastSpeaker;
};
#if SHENMUE_DC_HOST

static_assert(sizeof(ScenarioEventContextPrefix) == (SHENMUE_KIND == SHENMUE_KIND_GAMEJAM ? 0x38 : 0x3c), "native scenario prefix extent");
static_assert(offsetof(ScenarioEventContextPrefix, activeCharacter) == 0x18, "native active character slot");
static_assert(offsetof(ScenarioEventContextPrefix, freeTalkCharacter) == 0x24, "native free talk character slot");
static_assert(sizeof(ScenarioLineContext) == 0x24, "native scenario line view size");
static_assert(offsetof(ScenarioLineContext, cueCursor) == 0x14, "native cue cursor slot");
static_assert(offsetof(ScenarioLineContext, lastSpeaker) == 0x20, "native last speaker slot");
#endif

#define SCENARIO_LINE_CONTEXT (reinterpret_cast<ScenarioLineContext *>(g_scenarioEventContext))
#define SCENARIO_CUE_CURSOR (SCENARIO_LINE_CONTEXT->cueCursor)
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t ScntSigned12(std::uint8_t opcode, const std::byte *cursor) {
    const std::uint32_t value = ((opcode & 15U) << 8) | *cursor;
    return static_cast<std::int32_t>((value ^ 0x800U) - 0x800U);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t ScntSigned20(std::uint8_t opcode, const std::byte *cursor) {
    const std::uint32_t value = ((opcode & 15U) << 16) | (cursor[0] << 8) | cursor[1];
    return static_cast<std::int32_t>((value ^ 0x80000U) - 0x80000U);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#define SCENARIO_LINE_CLOCK() (static_cast<float>(g_scenarioLineStartTicks - *reinterpret_cast<std::uint32_t *>(kFrameTimerCounterRegister)) / 12500000.0f)
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#define SCENARIO_FRAME_TICKS() (*reinterpret_cast<std::uint32_t *>(kFrameTimerCounterRegister))
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
shen_name *GetScenarioCharacterAdmissionNames() {
    return g_scenarioCharacterAdmissionNames;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
Vector3 *srchGetScenarioAdmissionPositions() {
    return g_scenarioAdmissionPositions;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
shen_name GetActiveFreeTalkCharacter() {
    if (!g_scenarioEventContext)
        return 0;
    if (!g_scenarioEventContext->activeCharacter)
        return 0;
    const ScenarioFreeTalkCharacter *const record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
    if (!record)
        return 0;
    if (record->executionState == 3)
        return 0;
    if (IsSystemScenarioRecordName(record->name))
        return 0;
    return record->name;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t HasActiveFreeTalkCharacter() {
    return GetActiveFreeTalkCharacter() != 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
shen_name GetActiveScenarioCharacter() {
    return g_scenarioEventContext->activeCharacter;
}
#endif

// @verified - d
bool IsScenarioCharacterForcedVisible(shen_name character) {
#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) == 0)
        return false;
    if (ScenarioCharacterIsRyo(character))
        return true;
    if (g_scenarioEventContext->activeCharacter == character)
        return true;
#endif
    for (std::int32_t index = 0; index < g_freeTalkVisibleCharacterCount; ++index) {
        if (g_freeTalkVisibleCharacters[index] == character)
            return true;
    }
    return false;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool scenIsRecordRunning(shen_name character) {
    if (!g_scenarioEventContext)
        return false;
    const ScenarioFreeTalkCharacter *const record = FindScenarioFreeTalkCharacter(character);
    if (record) {
        if (record->executionState != 3)
            return true;
        return false;
    }
    return false;
}
#endif

// @verified - d
std::int32_t ScenarioCharacterIsRyo(shen_name name) {
    if (name) {
        Character *const character = scenFindChara(g_scenarioEventContext->scenarioTask, name);
        const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        if (control->ryo == character || name == CHARACTER_NAME_RYO || name == CHARACTER_NAME_NULL || name == CHARACTER_NAME_AKIR ||
            name == CHARACTER_NAME_AKID || name == CHARACTER_NAME_JAKR || name == CHARACTER_NAME_AKI)
            return 1;
    }
    return 0;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
Character *ResolveScenarioTalkCharacter(shen_name name) {
    if (name == CHARACTER_NAME_AKIR || name == CHARACTER_NAME_RYO) {
        const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        return control->ryo;
    }
    return scenFindChara(g_scenarioEventContext->scenarioTask, name);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t IsSystemScenarioRecordName(shen_name name) {
    std::int32_t result = 0;
    if ((name & 0xffffU) == 0x5953U && (name & 0xff000000U) != 0x5f000000U)
        result = 1;
    return result;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t GetScenarioTalkCompletedCount(const ScenarioFreeTalkCharacter *character) {
    return character ? static_cast<std::int8_t>(character->state->counts.completedCount) : 0;
}
#endif

// @verified - d
void SetScenarioTalkCompletedCount(ScenarioFreeTalkCharacter *character, std::int32_t count) {
    if (character) {
        std::uint8_t *const value = &character->state->counts.completedCount;
        if (count >= 0) {
            if (count > 100)
                count = 100;
            *value = static_cast<std::uint8_t>(count);
        } else
            *value = 0;
    }
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t GetScenarioTalkActivationCount(const ScenarioFreeTalkCharacter *character) {
    return character ? static_cast<std::int8_t>(character->state->counts.activationCount) : 0;
}
#endif

// @verified - d
void SetScenarioTalkActivationCount(ScenarioFreeTalkCharacter *character, std::int32_t count) {
    if (character) {
        std::uint8_t *const value = &character->state->counts.activationCount;
        if (count >= 0) {
            if (count > 100)
                count = 100;
            *value = static_cast<std::uint8_t>(count);
        } else
            *value = 0;
    }
}

// @verified - d
void FreeTalkCharacterUpdateNullsub(Character *character, void *) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    SetFlagForToken(character, CHARACTER_FREE_TALK, 0);
#endif
}

// @verified - d
void FreeTalkCharacterCleanup(Character *character, void *payload) {
    if (!character || !payload)
        return;
    ScenarioFreeTalkCharacter *const component = static_cast<ScenarioFreeTalkCharacter *>(payload);
    if (!component->localState.registration)
        return;
    FreeTalkRegistration *const registration = component->localState.registration;
    if (character != registration->character || component != registration->component)
        return;
    if (registration->previous)
        registration->previous->next = registration->next;
    else
        g_freeTalkRegistrations = registration->next;
    if (registration->next)
        registration->next->previous = registration->previous;
    ClearRecord(*registration);
    registration->next = g_freeTalkFreeRegistrations;
    g_freeTalkFreeRegistrations = registration;
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void TickScenarioFlagNotification() {
    if (UpdateSelectorMemo() || scenIsInArea(SHEN_NAME4('A', 'R', 'K', '0'))) {
        g_scenarioFlagNotificationPending = 0;
        g_scenarioFlagNotificationShown = 0;
    }
    if (plymIsSearchBlocked() || IsScenarioBusy() || !g_scenarioFlagNotificationPending)
        return;
    g_scenarioFlagNotificationFrames = static_cast<std::int32_t>(static_cast<std::uint32_t>(g_scenarioFlagNotificationFrames) + 1U);
    if (g_scenarioFlagNotificationFrames <= 3)
        return;
    g_scenarioFlagNotificationPending = 0;
    g_scenarioFlagNotificationShown = 1;
    void *const jingle = shenPlayAudioWithFlags(scenarioMemoJingle, 2);
    g_scenarioFlagNotificationJingle = jingle;
    RequestHelpIconItemPrompt();
}
#endif

// @verified - d
void NotifyScenarioMemoFlag(std::int32_t flag) {
    g_scenarioFlagNotificationJingle = 0;
    if (!NotifyMemoFlag(flag, true))
        return;
    switch (flag) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 9:
    case 147:
    case 513:
    case 536:
    case 1121:
    case 1127:
    case 1652:
    case 2100:
#endif
    case 88:
    case 89:
    case 106:
    case 304:
    case 426:
    case 455:
    case 467:
    case 552:
    case 686:
    case 1204:
    case 1587:
        return;
    default:
        g_scenarioFlagNotificationPending = 1;
        g_scenarioFlagNotificationFrames = 0;
        return;
    }
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const std::int8_t scenarioFlagBitMasks[8] = {1, 2, 4, 8, 16, 32, 64, -128};
#else
static const std::int8_t scenarioFlagBitMasks[8] = {1, 2, 4, 8, 16, 32, 64, -128};
#endif

void ClearOrSetShenmueFlags(std::int32_t flag, std::int32_t enabled) {
    if (flag >= 4096)
        return;
    if (enabled) {
        NotifyScenarioMemoFlag(flag);
        std::uint8_t *bank = g_scenarioInternalFlags;
        bank[flag >> 3] |= scenarioFlagBitMasks[flag & 7];
    } else {
        std::uint8_t *bank = g_scenarioInternalFlags;
        bank[flag >> 3] &= ~scenarioFlagBitMasks[flag & 7];
    }
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2

std::int32_t GetScenarioScratchFlag(std::int32_t flag) {
    if (flag <= 1023) {
        const std::uint8_t *data = reinterpret_cast<const std::uint8_t *>(g_scenarioPersistentScratch);
        data += flag >> 3;
        if (*data & scenarioFlagBitMasks[flag & 7])
            return 1;
        return 0;
    }
    return 0;
}
#endif

// @verified - d
void SetStoryFlag(std::int32_t flag, std::int32_t enabled) {
    if (flag >= 64)
        return;
    if (enabled)
        g_scenarioStoryFlags[flag >> 3] |= scenarioFlagBitMasks[flag & 7];
    else
        g_scenarioStoryFlags[flag >> 3] &= ~scenarioFlagBitMasks[flag & 7];
}

// @verified - d
void SetScenarioByteStat(std::int32_t index, std::int32_t value) {
    if (index < 64) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (value < 0)
            value = 0;
        if (value > 255)
            value = 255;
#endif
        std::uint8_t *const data = g_scenarioByteStats;
        data[index] = static_cast<std::uint8_t>(value);
    }
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
shen_name *GetScenarioFreeTalkParticipants(shen_name name) {
    if (FindScenarioFreeTalkCharacter(name))
        return g_freeTalkVisibleCharacters;
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t StartScenarioFreeTalkRecord(shen_name name, std::int32_t root) {
    if (!g_scenarioFreeTalkPhase || IsScenarioBusy())
        return 0;
    ScenarioFreeTalkCharacter *record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
    if (record)
        InterruptScenarioFreeTalkRecord(record);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FreeTalkRegistration *registration = 0;
#endif
    FlushScenarioActionQueue();
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FreeTalkRegistration *registration = g_freeTalkRegistrations;
    while (registration && registration->name != name)
        registration = registration->next;
    record = registration ? registration->component : 0;
#else
    record = FindScenarioFreeTalkCharacter(name);
    if (!record) {
        registration = g_freeTalkRegistrations;
        while (registration && registration->name != name)
            registration = registration->next;
        record = registration ? registration->component : 0;
    }
#endif
    if (record) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        registration->availability = 1;
        g_scenarioEventContext->flags |= 1U;
        g_scenarioEventContext->activeCharacter = name;
#else
        if (registration)
            registration->availability = 1;
        ScenarioEventContextPrefix *const context = g_scenarioEventContext;
        context->flags |= 1U;
        context->activeCharacter = name;
#endif
        g_scenarioFaceForwardMode = g_scenarioFacingCommandsIssued = g_scenarioPlayerFacingIssued = g_scenarioNpcFacingIssued =
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            g_scenarioPlayerLookTargetPending =
#endif
            0;
        g_scenarioSuppressPlayerFacing = g_scenarioSuppressNpcFacing = 1;
        g_freeTalkVisibleCharacterCount = g_scenarioSelectionCount = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        g_scenarioEventContext->flags |= ScenarioConversationActive;
        g_scenarioEventContext->flags |= ScenarioForceInteraction;
#else
        context->flags |= ScenarioConversationActive | ScenarioForceInteraction;
#endif
        record->executionState = 0;
        record->state->flags &= ~4U;
        record->state->flags &= ~2U;
        record->requestedSection = root;
        record->flags |= ScenarioTalkSelected;
        record->flags &= ~ScenarioTalkWaitAction;
        record->flags &= ~ScenarioTalkWaitStart;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        record->flags &= ~ScenarioTalkPromptClockStarted;
#endif
    }
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void StopScenarioFreeTalkRecord() {
    ScenarioEventContextPrefix *const context = g_scenarioEventContext;
    context->flags &= ~1U;
    context->flags &= ~ScenarioForceInteraction;
    context->flags &= ~ScenarioConversationActive;
    ScenarioFreeTalkCharacter *const record = FindScenarioFreeTalkCharacter(context->activeCharacter);
    if (record) {
        EndScenarioPlayerPresentation(0);
        ReleaseScenarioTalkInput();
        InterruptScenarioFreeTalkRecord(record);
    }
    g_scenarioEventContext->activeCharacter = 0;
    FlushScenarioActionQueue();
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void InitiateCleanupForSceneChara(shen_name name) {
    FreeTalkRegistration *registration;
    ScenarioFreeTalkCharacter *record;
    if (!g_scenarioFreeTalkPhase)
        return;
    if (((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1))
        do {
            if (name == g_scenarioEventContext->activeCharacter)
                return;
        } while (0);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (name == 0xffffffffU) {
        for (std::int32_t index = 0; index < static_cast<std::int32_t>(kSavedFreeTalkStateCount); ++index) {
            g_savedFreeTalkStates[index].stateBits.restart = 1;
            g_savedFreeTalkStates[index].stateBits.resetOffset = 1;
            g_savedFreeTalkStates[index].stateBits.active = 0;
            g_savedFreeTalkStates[index].stateBits.followPrompt = 0;
            g_savedFreeTalkStates[index].stateBits.completed = 0;
            g_savedFreeTalkStates[index].stateBits.resume = 0;
            g_savedFreeTalkStates[index].resumeOffsets[0] = 0;
            g_savedFreeTalkStates[index].resumeOffsets[2] = 0;
            g_savedFreeTalkStates[index].resumeOffsets[1] = 0;
            g_savedFreeTalkStates[index].resumeOffsets[3] = 0;
        }
        for (registration = g_freeTalkRegistrations; registration; registration = registration->next) {
            record = registration->component;
            record->executionState = 0;
            record->state->stateBits.restart = 1;
            record->state->stateBits.resetOffset = 1;
            record->state->stateBits.active = 0;
            record->state->stateBits.followPrompt = 0;
            record->state->stateBits.completed = 0;
            record->state->stateBits.resume = 0;
            record->state->resumeOffsets[0] = 0;
            record->state->resumeOffsets[2] = 0;
            record->state->resumeOffsets[1] = 0;
            record->state->resumeOffsets[3] = 0;
            record->runtime.cursor = record->script;
            SetScenarioTalkCompletedCount(record, 0);
            SetScenarioTalkActivationCount(record, 0);
            record->flags &= ~ScenarioTalkWaitAction;
            record->flags &= ~ScenarioTalkWaitStart;
            record->flags &= ~ScenarioTalkResumeReached;
        }
        return;
    }
#endif
    registration = g_freeTalkRegistrations;
    while (registration && registration->name != name)
        registration = registration->next;
    if (!registration)
        return;
    record = registration->component;
    record->executionState = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    record->state->flags |= 4U;
    record->state->flags |= 1U;
    record->state->flags &= 0xfffdU;
    record->state->resumeOffsets[3] = 0;
#else
    record->state->stateBits.restart = 1;
    record->state->stateBits.resetOffset = 1;
    record->state->stateBits.active = 0;
    record->state->stateBits.followPrompt = 0;
    record->state->stateBits.completed = 0;
    record->state->stateBits.resume = 0;
#endif
    record->state->resumeOffsets[0] = 0;
    record->state->resumeOffsets[2] = 0;
    record->state->resumeOffsets[1] = 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    record->state->resumeOffsets[3] = 0;
#endif
    record->runtime.cursor = record->script;
    SetScenarioTalkCompletedCount(record, 0);
    SetScenarioTalkActivationCount(record, 0);
    record->flags &= ~ScenarioTalkWaitAction;
    record->flags &= ~ScenarioTalkWaitStart;
    record->flags &= ~ScenarioTalkResumeReached;
}
#endif

// @verified - d
ScenarioFreeTalkCharacter *FindScenarioFreeTalkCharacter(shen_name character) {
    ScenarioFreeTalkCharacter *record = 0;
    if (character) {
        FreeTalkRegistration *registration = g_freeTalkRegistrations;
        if (character & 0xffff0000U) {
            for (std::int32_t index = 0; index < g_scenarioEventContext->residentCharacterCount; ++index) {
                if (character == g_residentFreeTalkCharacters[index].name)
                    return &g_residentFreeTalkCharacters[index];
            }
            while (registration && registration->name != character)
                registration = registration->next;
        } else {
            while (registration && (kScenarioTalkGameJam ? static_cast<std::uint16_t>(registration->savedStateIndex) : registration->savedStateIndex) != character)
                registration = registration->next;
        }
        if (registration && registration->availability > 0)
            record = registration->component;
    }
    return record;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ReadFreeTalk() {
    if (!g_scenarioEventContext)
        return;
    std::memset(g_residentFreeTalkCharacters, 0, sizeof(g_residentFreeTalkCharacters));
    std::int32_t count = 0;
    const std::byte *record;
    if (g_systemTalkData) {
        record = g_systemTalkData + 0x10;
        if (*reinterpret_cast<const std::uint32_t *>(record)) {
            do {
                ExpandFreeTalkRecord(record, &g_residentFreeTalkCharacters[count]);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                g_residentFreeTalkCharacters[count].state = &g_residentFreeTalkCharacters[count].localState.saved;
#endif
                g_residentFreeTalkCharacters[count].executionState = 0;
                record += reinterpret_cast<const std::uint32_t *>(record)[1];
                if (++count > 15)
                    break;
            } while (*reinterpret_cast<const std::uint32_t *>(record));
        }
    }
    char filename[20];
    std::memcpy(filename, scenarioActTalkFile, sizeof(scenarioActTalkFile));
    filename[7] += g_loadedActNumber;
    if (!shenFileExists(scenarioMiscDirectory, filename))
        std::memcpy(filename, scenarioFreeTalkFile, sizeof(scenarioFreeTalkFile));
    const std::byte *const loaded = static_cast<const std::byte *>(static_cast<const void *>(shenLoadFile(&scenarioMiscDirectory[0], filename, SHEN_NAME4('S', 'C', 'T', 'T'))));
    g_externalFreeTalkRecords = loaded;
    if (g_externalFreeTalkRecords) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (*reinterpret_cast<const std::uint32_t *>(g_externalFreeTalkRecords) == SHEN_NAME4('S', 'C', 'N', 'F'))
            g_externalFreeTalkRecords += 0x10;
        else
            g_externalFreeTalkRecords = 0;
#else
        switch (*reinterpret_cast<const std::uint32_t *>(g_externalFreeTalkRecords)) {
        case SHEN_NAME4('S', 'C', 'N', 'F'):
            g_externalFreeTalkRecords += 0x10;
            break;
        default:
            g_externalFreeTalkRecords = 0;
        }
#endif
    }
    g_extraFreeTalkRecord = 0;
    if (g_externalFreeTalkRecords) {
        record = g_externalFreeTalkRecords;
        if (*reinterpret_cast<const std::uint32_t *>(record)) {
            do {
                if (*reinterpret_cast<const std::uint32_t *>(record) == SHEN_NAME4('E', 'X', 'T', 'R'))
                    g_extraFreeTalkRecord = record;
                record += reinterpret_cast<const std::uint32_t *>(record)[1];
            } while (*reinterpret_cast<const std::uint32_t *>(record));
        }
    }
    if (g_scenarioEventContext->freeTalkData) {
        const std::byte *const end = g_scenarioEventContext->freeTalkData + reinterpret_cast<const std::uint32_t *>(g_scenarioEventContext->freeTalkData)[1];
        record = g_scenarioEventContext->freeTalkData + 0x10;
        if (count <= 15 && record < end) {
            do {
                ExpandFreeTalkRecord(record, &g_residentFreeTalkCharacters[count]);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                g_residentFreeTalkCharacters[count].state = &g_residentFreeTalkCharacters[count].localState.saved;
#endif
                g_residentFreeTalkCharacters[count].executionState = 0;
                record += reinterpret_cast<const std::uint32_t *>(record)[1];
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                ++count;
            } while (count <= 15 && record < end);
#else
                if (++count > 15)
                    break;
            } while (record < end);
#endif
        }
    }
    g_scenarioEventContext->residentCharacterCount = count;
    if (!g_scenarioEventContext->freeTalkCharacter) {
        g_scenarioEventContext->freeTalkCharacter = AddCharacterHandler(3);
        if (g_scenarioEventContext->freeTalkCharacter) {
            CreateScenarioCharacterId(g_scenarioEventContext->scenarioTask, SHEN_NAME4('$', 'f', 'r', 'e'), g_scenarioEventContext->freeTalkCharacter);
            SetCharacterActive(g_scenarioEventContext->freeTalkCharacter, 0);
            HLib::SetupTimedTask(GetCharacterHandlerTask(g_scenarioEventContext->freeTalkCharacter), 0);
        }
    }
    reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->randomSelectionCount = 0;
    for (count = 0; count < 3; ++count)
        reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->randomSelections[count] = 0;
    g_scenarioEventContext->padControlData = AllocatePadControlEntry();
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void scenUpdateFreeTalkInteraction() {
    if (!GetParentMenu() && ((g_scenarioEventContext->flags >> ScenarioForceInteractionBit) & 1U) == 0)
        return;
    if (UpdateSelectorMemo() ||
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        IsAnyItemSelectActive() ||
#endif
        IsSaveAllowed())
        return;
    if (!IsScreenFilmNotShowing(reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask))->filmTask))
        return;
    g_scenarioEventContext->flags &= ~ScenarioRecordExecuting;
    g_scenarioEventContext->flags &= ~ScenarioRootRequested;
    FreeTalkRegistration *selected = 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ScenarioFreeTalkCharacter *record;
#endif
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const std::int32_t authorActive = plymIsAuthorTargetActive();
    ScenarioEventContextPrefix *const context = g_scenarioEventContext;
    std::uint32_t forcedAuthor = 0;
    if ((context->flags >> ScenarioForceInteractionBit) & 1U)
        forcedAuthor = context->activeCharacter == SCENARIO_INTERNAL_CHARACTER;
    const bool hasAuthorControl = authorActive != 0;
    context->flagBits.authorControl = forcedAuthor | hasAuthorControl;
#endif
    scenUpdateCandidateAvailability();
    if (g_scenarioEventContext->flags & 1U) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        ScenarioFreeTalkCharacter *const record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
#else
        record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
#endif
        if (record) {
            scenExecuteRecord(record);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            record->state->stateBits.completed = record->executionState == 3;
#endif
            if (IsScenarioActiveRecordIdle()) {
                g_scenarioEventContext->flags &= ~ScenarioForceInteraction;
                g_scenarioEventContext->flags &= ~1U;
                g_scenarioEventContext->activeCharacter = shen_name();
                g_scenarioEventContext->flags &= ~ScenarioConversationActive;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                record->flags &= ~ScenarioTalkPromptClockStarted;
#endif
            }
        }
    } else {
        if (((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) == 0) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            const ScenarioFreeTalkCharacter *const active = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
            if (!active || !(active->flags & (ScenarioTalkWaitStart | ScenarioTalkWaitFollow | ScenarioTalkWaitEnd))) {
#else
            record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
            if (!record || !(record->flags & (ScenarioTalkWaitStart | ScenarioTalkWaitFollow | ScenarioTalkWaitEnd))) {
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                const bool lockon = srchCheckFlags(3) >= 0;
                g_scenarioEventContext->flags &= ~0x20U;
#else
                const bool lockon = srchHasActiveLockonTarget();
#endif
                selected = srchEvaluateSearchTarget();
                for (FreeTalkRegistration *candidate = g_freeTalkRegistrations; candidate; candidate = candidate->next) {
                    if (CanActivateScenarioCandidate() && (kScenarioTalkGameJam ? candidate->availability > 0 : candidate->availability != 0)) {
                        SelectCharacterFacialNode(candidate->character, candidate == selected &&
                            (kScenarioTalkGameJam ? selected->searchState > 0 : selected->searchState != 0));
                        SetFaceFlagsForChara(candidate->character, 1);
                    }
                    if (lockon)
                        candidate->availability = -3;
                    if (candidate->availability > 0 && candidate != selected) {
                        if (candidate->searchState == 1)
                            candidate->searchState = 2;
                        scenActivateCandidate(candidate);
                    }
                }
                if (selected && selected->availability > 0)
                    scenActivateCandidate(selected);
            }
        }
        if (g_scenarioEventContext->activeCharacter == g_scenarioEventContext->previousCharacter && g_scenarioEventContext->activeCharacter) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            ScenarioFreeTalkCharacter *const record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
#else
            record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
#endif
            if (record) {
                scenExecuteRecord(record);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                record->state->stateBits.completed = record->executionState == 3;
#endif
            } else
                reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->pendingCharacter = g_scenarioEventContext->activeCharacter;
        } else {
            g_scenarioEventContext->previousCharacter = g_scenarioEventContext->activeCharacter;
        }
    }
    if (!selected)
        return;
    if (selected->component->name ==
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        static_cast<std::uint32_t>(srchCheckFlags(6))
#else
        GetSearchCharacterName()
#endif
    ) {
        if (g_scenarioRetainedState950) {
            if (QueryNpcRouteLiveState(selected->component->name) == 11)
                return;
            SetScenarioFollowCharacter(shen_name());
            camCtrlSetState(0);
            g_scenarioRetainedState950 = 0;
        } else if (QueryNpcRouteLiveState(selected->component->name) == 11) {
            g_scenarioRetainedState950 = 0xffffffffU;
        }
    } else {
        g_scenarioRetainedState950 = 0;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void GetScenarioSearchPosition(FreeTalkRegistration *candidate, Vector3 *position) {
    const Matrix4x4 *const matrices = mtwkGetDrawOverrideData(candidate->motionWork);
    if (matrices) {
        Vector3i rotation;
        GetCharacterWorldPosition(candidate->character, position);
        GetCharacterWorldRotation(candidate->character, &rotation);
        matrix_stack::PushUnitMatrix();
        Matrix4x4::preTranslate(position->x, position->y, position->z);
        Matrix4x4::SetViewMatrixFromEuler(rotation.x, rotation.y, rotation.z);
        Matrix4x4::MultiplyWithPrePassMatrix(&matrices[candidate->meshIndex]);
        matrix_stack::GetTranslation(position);
        PopCurrentMatrix(1);
    } else if (!candidate->motionWork || !mtwkGetBonePosition(candidate->motionWork, static_cast<MotionBoneId>(5), position)) {
        GetCharacterWorldPosition(candidate->character, position);
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
FreeTalkRegistration *srchEvaluateSearchTarget() {
    Vector3 position, selectedPosition;
    std::int16_t yaw;
    float distance;
    FreeTalkRegistration *candidate, *selected, *focused;
    float selectedDistance, sine;
    std::int32_t selectedYaw, focusedYaw, bestBucket, count, bucket, index;
    Character *ryo;
    focused = 0;
    selected = 0;
    selectedDistance = 1000.0f;
    selectedYaw = 0x7fff;
    focusedYaw = 0x7fff;
    bestBucket = 999;
    count = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const shen_name focus(static_cast<std::uint32_t>(srchCheckFlags(6)));
    scenarioSearchHasLockonPosition = srchCheckFlags(3) >= 0;
#else
    const shen_name focus = GetSearchCharacterName();
    scenarioSearchHasLockonPosition = srchHasActiveLockonTarget();
#endif
    if (scenarioSearchHasLockonPosition)
        scenarioSearchHasLockonPosition = RetrieveSearchFlagFromPtr(scenarioSearchLockonPosition);
    ryo = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask))->ryo;
    if (ryo && plymCanEvaluateSearchTargets()) {
        charaGetMotWorldPos(ryo, 5, &scenarioSearchPlayerPosition);
        scenarioSearchPlayerYaw = shenGetRotYFromNode(ryo);
        scenarioSearchFocusPosition = scenarioSearchPlayerPosition;
        if (focus)
            for (candidate = g_freeTalkRegistrations; candidate; candidate = candidate->next)
                if (focus == candidate->name) {
                    GetScenarioSearchPosition(candidate, &scenarioSearchFocusPosition);
                    break;
                }
        matrix_stack::UpdateWorldToScreenMatrix(640.0f, 480.0f);
        SetDebugScreenTextPosition(3, 7);
        for (candidate = g_freeTalkRegistrations; candidate; candidate = candidate->next) {
            std::uint32_t table = reinterpret_cast<std::uint32_t>(g_scenarioAdmissionPositions);
            if (!candidate->availability)
                continue;
            candidate->searchState = EvaluateScenarioSearchGeometry(candidate, &position, &distance, &yaw);
            candidate->distance = distance;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (candidate->availability > 0 && distance > 9.0f)
                candidate->availability = -2;
            if (candidate->searchState <= 0)
                continue;
#else
            if (candidate->availability > 0 && candidate->searchState < 0)
                candidate->availability = -2;
            if (!candidate->searchState)
                continue;
#endif
            if (count < 30) {
                char *row = reinterpret_cast<char *>(count * sizeof(Vector3));
                *reinterpret_cast<Vector3 *>(row + table) = position;
                g_scenarioCharacterAdmissionNames[count] = candidate->name;
                ++count;
            }
            if (focus && focus == candidate->name) {
                focused = candidate;
                focusedYaw = yaw;
            }
            sine = dc::sdk::SinFixed(yaw);
            sine = sine * sine * 3.0f + 1.0f;
            bucket = static_cast<std::int32_t>(NativeSqrt(distance * sine) * 3.3333299f - 1.9f);
            if (bucket < 0)
                bucket = 0;
            if (bucket >= bestBucket - 1) {
                if (bucket > bestBucket)
                    continue;
                if ((yaw < 0 ? -yaw : yaw) >= (selectedYaw < 0 ? -selectedYaw : selectedYaw))
                    continue;
            }
            selected = candidate;
            selectedPosition = position;
            selectedDistance = distance;
            selectedYaw = yaw;
            bestBucket = bucket;
        }
        if (focused) {
            selected = focused;
            selectedPosition = scenarioSearchFocusPosition;
            selectedDistance = selected->distance;
            selectedYaw = focusedYaw;
            if (focus != g_scenarioEventContext->activeCharacter) {
                ScenarioFreeTalkCharacter *const previous = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
                if (previous)
                    previous->runtime.pendingCursor = 0;
                g_scenarioEventContext->activeCharacter = focus;
            }
        } else if (focus) {
            selected = 0;
        }
        if (selected) {
            for (index = 0; index < count; ++index)
                if (g_scenarioCharacterAdmissionNames[index] == selected->name)
                    break;
            if (index >= count) {
                Vector3 *table = g_scenarioAdmissionPositions;
                std::uint32_t row = count * sizeof(Vector3);
                *reinterpret_cast<Vector3 *>(reinterpret_cast<char *>(table) + row) = selectedPosition;
                g_scenarioCharacterAdmissionNames[count++] = selected->name;
            }
        }
    }
    g_scenarioCharacterAdmissionNames[count] = shen_name();
    reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->selectedTargetDistanceSquared = selectedDistance;
    reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->selectedTargetAbsYaw = static_cast<std::uint16_t>(selectedYaw < 0 ? -selectedYaw : selectedYaw);
    return selected;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void scenActivateCandidate(FreeTalkRegistration *candidate) {
    ScenarioFreeTalkCharacter *const record = candidate->component;
    if (g_scenarioEventContext->activeCharacter && g_scenarioEventContext->activeCharacter != record->name)
        return;
    std::int8_t activate = candidate->searchState == 2 ? 0 : candidate->searchState;
    if (activate < 0 || candidate->distance < -100.0f)
        return;
    if ((record->flags >> ScenarioTalkCharacterActiveBit) & 1U)
        activate = 1;
    if ((record->flags >> 1) & 1U)
        activate = 1;
    if (!activate) {
        if (record->runtime.pendingCursor) {
            if (CanActivateScenarioCandidate() && (plymGetMovingFrames() > 0 || plymGetTurningFrames() > 0)) {
                g_scenarioEventContext->flags |= ScenarioConversationActive;
                record->runtime.savedCursor = record->runtime.cursor;
                record->runtime.cursor = record->runtime.pendingCursor;
                record->flags |= 2U;
                g_scenarioFaceForwardMode = g_scenarioFacingCommandsIssued = g_scenarioPlayerFacingIssued = g_scenarioNpcFacingIssued =
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    g_scenarioPlayerLookTargetPending =
#endif
                    0;
                g_scenarioSuppressPlayerFacing = g_scenarioSuppressNpcFacing = 1;
                activate = 1;
            }
            record->runtime.pendingCursor = 0;
        } else {
            if ((record->flags >> ScenarioTalkPreviouslySelectedBit) & 1U) {
                reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->pendingCharacter = record->name;
                if (g_scenarioEventContext->activeCharacter == record->name) {
                    g_scenarioEventContext->activeCharacter = shen_name();
                    g_scenarioEventContext->flags &= ~ScenarioConversationActive;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    record->flags &= ~ScenarioTalkPromptClockStarted;
#endif
                }
                record->flags &= ~ScenarioTalkPreviouslySelected;
                InterruptScenarioFreeTalkRecord(record);
            }
            record->flags &= ~ScenarioTalkSelected;
            if (((record->flags >> (kScenarioTalkGameJam ? ScenarioTalkParticipantsAbsentBit : ScenarioTalkCompletedResumeBit)) & 1U) && (record->state->flags & 4U)) {
                record->executionState = 3;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                record->flags &= ~ScenarioTalkParticipantsAbsent;
                record->flags &= ~ScenarioTalkResumeReached;
#else
                record->flags &= ~ScenarioTalkCompletedResume;
                record->flags &= ~ScenarioTalkResumeReached;
#endif
                record->state->resumeOffsets[1] = 0;
                record->state->resumeOffsets[2] = 0;
            }
        }
    }
    if (activate) {
        const ScenarioFreeTalkCharacter *const previous = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
        if (previous && g_scenarioEventContext->activeCharacter != record->name && ((previous->flags >> (kScenarioTalkGameJam ? 17 : 16)) & 1U))
            activate = 0;
    }
    if (!activate)
        return;
    if (((record->flags >> ScenarioTalkPreviouslySelectedBit) & 1U) == 0)
        record->flags |= ScenarioTalkPreviouslySelected;
    record->flags |= ScenarioTalkSelected;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    g_scenarioEventContext->flags |= 0x20U;
#endif
    g_scenarioEventContext->activeCharacter = record->name;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static std::int32_t EvaluateScenarioSearchGeometry(FreeTalkRegistration *candidate, Vector3 *position, float *distance, std::int16_t *yaw) {
    ScenarioFreeTalkCharacter *record;
    std::int32_t index;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    Character *character;
    std::int32_t targetYaw;
    std::int32_t found = 0;
    const shen_name focus(static_cast<std::uint32_t>(srchCheckFlags(6)));
#else
    std::int8_t found = 0;
    const shen_name focus = GetSearchCharacterName();
#endif
    float dx, dy, dz, margin;
    dx = dz = 0.0f;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    margin = candidate->searchState > 0 ? 0.3f : -0.3f;
#else
    margin = candidate->searchState ? 1.0f : -0.6f;
#endif
    *yaw = 0x7fff;
    record = candidate->component;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    character = candidate->character;
#endif
    if (!record->approachCount) {
        GetScenarioSearchPosition(candidate, position);
        dx = position->x - scenarioSearchPlayerPosition.x;
        dy = position->y - scenarioSearchPlayerPosition.y;
        dz = position->z - scenarioSearchPlayerPosition.z;
        *distance = dx * dx + dz * dz;
        if (focus == record->name)
            dy = 0.0f;
        if ((dy < 0.0f ? -dy : dy) > 2.0f)
            *distance = 99999.0f;
    } else {
        *distance = 99999.0f;
        record->selectedApproachPoint = 0;
        for (index = 0; index < static_cast<std::int8_t>(record->approachCount); ++index) {
            dx = reinterpret_cast<const Vector3 *>(record->vectors)[index].x - scenarioSearchPlayerPosition.x;
            dy = reinterpret_cast<const Vector3 *>(record->vectors)[index].y - scenarioSearchPlayerPosition.y;
            dz = reinterpret_cast<const Vector3 *>(record->vectors)[index].z - scenarioSearchPlayerPosition.z;
            float value = dx * dx + dy * dy + dz * dz;
            if ((dy < 0.0f ? -dy : dy) > 2.0f)
                value = 99999.0f;
            if (*distance > value) {
                *distance = value;
                record->selectedApproachPoint = reinterpret_cast<const Vector3 *>(record->vectors) + index;
            }
        }
        *position = *record->selectedApproachPoint;
        dy = position->y - scenarioSearchPlayerPosition.y;
    }
    const std::int16_t angle = InverseFixedAtan2(dx, dz);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    targetYaw = static_cast<std::int16_t>(angle - 0x8000);
#endif
    *yaw = static_cast<std::int16_t>(scenarioSearchPlayerYaw - angle);
    if (!(*distance < 14.0f)) {
        record->state->flags &= ~2U;
        record->state->flags |= 4U;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        record->state->flags &= ~8U;
#endif
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    record->flags &= ~ScenarioTalkPlayerUnavailable;
    if (*distance < 4.0f)
        record->flags |= ScenarioTalkPlayerUnavailable;
    index = 0;
    if (focus && (focus == record->name || !npcGetCanInteract(record->name))) {
        dx = position->x - scenarioSearchFocusPosition.x;
        dz = position->z - scenarioSearchFocusPosition.z;
        if (*distance < margin + 36.0f && (dy < 0.0f ? -dy : dy) < 2.0f && dx * dx + dz * dz < margin + 9.0f)
            index = 1;
    }
    if (scenarioSearchHasLockonPosition) {
        dx = position->x - scenarioSearchLockonPosition.x;
        dz = position->z - scenarioSearchLockonPosition.z;
        if (*distance < margin + 36.0f && (dy < 0.0f ? -dy : dy) < 2.0f && dx * dx + dz * dz < margin + 9.0f)
            index = 1;
    }
    if (!index && *distance < margin + 9.0f) {
        if (record->executionState != 3) {
            if (record->runtime.directionMode == 1) {
                if (static_cast<std::uint16_t>(record->runtime.maximumYaw - record->runtime.minimumYaw) <
                    static_cast<std::uint16_t>(targetYaw - record->runtime.minimumYaw))
                    index = -1;
            } else if (record->runtime.directionMode == 2 && character) {
                const std::int16_t localYaw = shenGetRotYFromNode(character);
                if (static_cast<std::uint16_t>(record->runtime.maximumYaw - record->runtime.minimumYaw) <
                    static_cast<std::uint16_t>(targetYaw - localYaw - record->runtime.minimumYaw))
                    index = -1;
            }
        }
        if (!index && static_cast<std::uint16_t>(angle - scenarioSearchPlayerYaw + 0x4000) <= 0x8000U) {
            Vector3 view;
            Matrix4x4::TransformPoint(*position, view);
            if (view.z < -0.1f) {
                Vector2 screen;
                matrix_stack::ProjectWorldPointToScreen(position, &screen);
                if (screen.x > 0.0f && screen.x < 640.0f && screen.y > 0.0f && screen.y < 480.0f)
                    index = 1;
            }
        }
    }
    if (index > 0) {
        if (focus && focus == record->name && npcGetCanInteract(focus)) {
            found = 1;
        } else {
            flddToggleFlag(0x1000U);
            if (!TestFieldWorldSegment(position, &scenarioSearchPlayerPosition))
                found = 1;
        }
    }
#else
    record->flags &= ~ScenarioTalkAllowUnforcedActivation;
    if (*distance < 4.0f)
        record->flags |= ScenarioTalkAllowUnforcedActivation;
    index = 0;
    if (*distance < margin + 9.0f && static_cast<std::uint16_t>(angle - scenarioSearchPlayerYaw + 0x4000) <= 0x8000U) {
        Vector3 view;
        Matrix4x4::TransformPoint(*position, view);
        if (view.z < -0.1f) {
            Vector2 screen;
            matrix_stack::ProjectWorldPointToScreen(position, &screen);
            if (screen.x > 0.0f && screen.x < 640.0f && screen.y > 0.0f && screen.y < 480.0f)
                index = 1;
        }
    }
    if (!index && focus && (focus == record->name || !npcGetCanInteract(record->name))) {
        dx = position->x - scenarioSearchFocusPosition.x;
        dz = position->z - scenarioSearchFocusPosition.z;
        if (*distance < margin + 36.0f && (dy < 0.0f ? -dy : dy) < 2.0f && dx * dx + dz * dz < margin + 9.0f)
            index = -1;
    }
    if (!index && scenarioSearchHasLockonPosition) {
        dx = position->x - scenarioSearchLockonPosition.x;
        dz = position->z - scenarioSearchLockonPosition.z;
        if (*distance < margin + 36.0f && (dy < 0.0f ? -dy : dy) < 2.0f && dx * dx + dz * dz < margin + 9.0f)
            index = -1;
    }
    if (index) {
        flddToggleFlag(0x1000U);
        if (TestFieldWorldSegment(position, &scenarioSearchPlayerPosition)) {
            if (focus && focus == record->name && (IsScenarioNpcFollowingPlayer(record->name) || npcGetCanInteract(record->name)) &&
                candidate->availability > 0)
                found = -1;
        } else {
            found = *distance > 9.0f ? -1 : static_cast<std::int8_t>(index);
        }
    }
#endif
    return found;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void InterruptScenarioFreeTalkRecord(ScenarioFreeTalkCharacter *record) {
    if (!record)
        return;
    if ((record->flags >> ScenarioTalkPresentationActiveBit) & 1U) {
        record->flags &= ~ScenarioTalkPresentationActive;
        g_scenarioEventContext->activeCharacter = 0;
        g_scenarioEventContext->previousCharacter = 0;
        record->flags &= ~ScenarioTalkSuppressCamera;
        EndScenarioPlayerPresentation(0);
        ConsumeScenarioCameraRestoreRequest();
    }
    record->flags &= ~ScenarioTalkWaitFollow;
    if (record->executionState == 7) {
        record->executionState = 1;
        record->flags &= ~ScenarioTalkWaitAction;
        record->flags &= ~ScenarioTalkSavedScript;
        record->runtime.savedCursor = 0;
    }
    if ((record->flags >> ScenarioTalkWaitStartBit) & 1U)
        record->flags &= ~ScenarioTalkWaitStart;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    record->flags &= ~ScenarioTalkPromptClockStarted;
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::uint32_t ReadScenarioActionQueue(std::uint32_t index, void *output, std::int32_t size) {
    ScenarioActionQueue &queue = scenarioActionQueueStorage[index];
    if (index >= 2)
        return 0xffffffffU;
    if (!queue.count)
        return 0;
    if (size < *reinterpret_cast<const std::int32_t *>(queue.read))
        return 0xffffffffU;
    --queue.count;
    const std::int32_t payloadSize = *reinterpret_cast<const std::int32_t *>(queue.read);
    std::memcpy(output, queue.read + 4, payloadSize);
    if (queue.read == queue.write) {
        *reinterpret_cast<std::uint32_t *>(queue.read) = 0;
    } else {
        queue.read += ((static_cast<std::uint32_t>(payloadSize) + 3U) & ~3U) + 4;
        if (queue.read >= queue.storage + sizeof(queue.storage))
            queue.read = queue.storage;
        const std::uint32_t nextSize = *reinterpret_cast<const std::uint32_t *>(queue.read);
        if (queue.read + 4 + nextSize > queue.storage + sizeof(queue.storage))
            queue.read = queue.storage;
    }
    return payloadSize;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool IsScenarioActiveRecordIdle() {
    const ScenarioFreeTalkCharacter *const record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
    if (!record)
        return true;
    const std::int32_t state = record->executionState;
    if (state > 3)
        return false;
    if (state <= 0)
        return false;
    if (!(record->flags & (ScenarioTalkWaitStart | ScenarioTalkWaitFollow | ScenarioTalkWaitEnd)))
        return true;
    return false;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void QueueScenarioRecordAction(ScenarioFreeTalkCharacter *record, std::int32_t action) {
    switch (action) {
    case 204:
        record->state->flags |= 1U;
        break;
    case 206:
        record->flags |= kScenarioTalkGameJam ? ScenarioTalkResumeAfterSection : ScenarioTalkMoneyIconOpen;
        break;
    }
    std::uint32_t data[2] = {record->name, static_cast<std::uint32_t>(action)};
    WriteScenarioActionQueue(g_scenarioActionQueueId, data, sizeof(data));
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void QueueScenarioCharacterAction(shen_name name, std::int32_t action) {
    std::uint32_t data[2] = {name, static_cast<std::uint32_t>(action)};
    WriteScenarioActionQueue(g_scenarioActionQueueId, data, sizeof(data));
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t ReadScenarioAcknowledgement(void *output) {
    return ReadScenarioActionQueue(g_scenarioAcknowledgementQueueId, output, 8);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void FlushScenarioActionQueue() {
    std::uint32_t action[2];
    while (ReadScenarioAcknowledgement(action)) {
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void GetScenarioFlagBanks(std::uint8_t **banks) {
    banks[0] = g_scenarioStoryFlags;
    banks[1] = g_scenarioInternalFlags;
    banks[2] = g_scenarioByteStats;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t AllocateScenarioActionQueue(shen_name name) {
    std::int32_t index;
    for (index = 0; index < 2; ++index)
        if (scenarioActionQueueStorage[index].name == name)
            return index;
    for (index = 0; index < 2; ++index) {
        if (!scenarioActionQueueStorage[index].name) {
            scenarioActionQueueStorage[index].name = name;
            scenarioActionQueueStorage[index].count = 0;
            scenarioActionQueueStorage[index].read = scenarioActionQueueStorage[index].write = scenarioActionQueueStorage[index].storage;
            *reinterpret_cast<std::uint32_t *>(scenarioActionQueueStorage[index].read) = 0;
            return index;
        }
    }
    return -1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t WriteScenarioActionQueue(std::uint32_t index, const void *input, std::uint32_t size) {
    ScenarioActionQueue &queue = scenarioActionQueueStorage[index];
    if (index >= 2)
        return -1;
    const std::uint32_t previousSize = *reinterpret_cast<const std::uint32_t *>(queue.write);
    if (previousSize)
        queue.write += ((previousSize + 3U) & ~3U) + 4;
    if (queue.write + (size + 4) > queue.storage + sizeof(queue.storage) - 4) {
        *reinterpret_cast<std::uint32_t *>(queue.write) = 0x80;
        queue.write = queue.storage;
    }
    if (queue.write < queue.read && queue.write + (size + 4) > queue.read)
        return -1;
    ++queue.count;
    *reinterpret_cast<std::uint32_t *>(queue.write) = size;
    std::memcpy(queue.write + 4, input, size);
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool CanActivateScenarioCandidate() {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!IsPlayerControlEnabled() &&
#else
    if (plymIsSearchBlocked() &&
#endif
        ((g_scenarioEventContext->flags >> ScenarioForceInteractionBit) & 1U) == 0)
        return false;
    if (GetParentMenu() != 7 && ((g_scenarioEventContext->flags >> ScenarioForceInteractionBit) & 1U) == 0)
        return false;
    if (UpdateSelectorMemo())
        return false;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (IsAnyItemSelectActive())
        return false;
#endif
    if (IsWristwatchOpenable() && ((g_scenarioEventContext->flags >> ScenarioForceInteractionBit) & 1U) == 0)
        return false;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (srchCheckFlags(3) >= 0)
#else
    if (srchHasActiveLockonTarget())
#endif
        return false;
    return true;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void EndScenarioConversation() {
    ScenarioFreeTalkCharacter *const record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
    if (record)
        InterruptScenarioFreeTalkRecord(record);
    for (std::int32_t index = 0; index < 101; ++index) {
        g_scenarioDialogueCues[index].triggerTime =
            static_cast<float>(g_scenarioLineStartTicks - *reinterpret_cast<std::uint32_t *>(kFrameTimerCounterRegister)) / 12500000.0f;
        g_scenarioDialogueCues[index].payload = 0;
        g_scenarioDialogueCues[index].speaker = shen_name();
        g_scenarioDialogueCues[index].retained0c = 0;
    }
    FlushScenarioActionQueue();
    ReleaseScenarioTalkInput();
    ConsumeScenarioCameraRestoreRequest();
    EndScenarioPlayerPresentation(0);
    if ((g_scenarioEventContext->flags >> 2) & 1)
        EndConversationCameraStream();
    g_scenarioEventContext->flags &= ~8U;
    g_scenarioEventContext->flags &= ~16U;
    g_scenarioEventContext->activeCharacter = shen_name();
    g_scenarioEventContext->flags &= ~1U;
    g_scenarioEventContext->flags &= ~ScenarioForceInteraction;
    g_scenarioEventContext->flags &= ~ScenarioLinePrepared;
    g_scenarioEventContext->flags &= ~ScenarioConversationActive;
    g_scenarioLineStartTicks = *reinterpret_cast<volatile std::uint32_t *>(kFrameTimerCounterRegister);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t IsScenarioBusy() {
    const bool conversationActive = cvsGet();
    return ((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) | static_cast<std::uint32_t>(conversationActive);
}
#endif

// @verified - d
std::int32_t HasScenarioCharacterControl() {
    const ScenarioEventContextPrefix *const context = g_scenarioEventContext;
    std::int32_t active = (context->flags >> ScenarioConversationActiveBit) & 1U;
    const ScenarioFreeTalkCharacter *const character = FindScenarioFreeTalkCharacter(context->activeCharacter);
    if (character && ((character->flags >> 1U) & 1U))
        active = 0;
    return active;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t HasScenarioRequestedRoot() {
    return (g_scenarioEventContext->flags >> ScenarioRootRequestedBit) & 1U;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool IsScenarioBusyForMainIcon() {
    if (cvsGet())
        return true;
    if ((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1) {
        if (!scenarioHardBusy)
            return true;
    }
    return false;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t scenCheckActiveRecordBusy() {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    return g_scenarioEventContext->activeCharacter && ((g_scenarioEventContext->flags >> ScenarioRecordExecutingBit) & 1U) == 0;
#else
    return FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter) && ((g_scenarioEventContext->flags >> ScenarioRecordExecutingBit) & 1U) == 0;
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void scenUpdateCandidateAvailability() {
    const ScenarioFreeTalkCharacter *record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
    if (!record || ((record->flags >> ScenarioTalkSelectedBit) & 1U) == 0) {
        g_scenarioFaceForwardMode = g_scenarioFacingCommandsIssued = g_scenarioPlayerFacingIssued = g_scenarioNpcFacingIssued =
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            g_scenarioPlayerLookTargetPending =
#endif
            g_scenarioSuppressPlayerFacing = g_scenarioSuppressNpcFacing = 0;
        if (g_scenarioEventContext->activeCharacter && ((g_scenarioEventContext->flags >> ScenarioForceInteractionBit) & 1U) == 0)
            EndScenarioConversation();
    }
    for (FreeTalkRegistration *candidate = g_freeTalkRegistrations; candidate; candidate = candidate->next) {
        const Character *const character = candidate->character;
        record = candidate->component;
        candidate->availability = 0;
        if (!character || !record || authGetLoaded() || !IsCharacterValid(character) || !IsOfThisVisibilityType(character, CVM_DisplayEnabled) ||
            !record->name || !record->source || !record->script)
            continue;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (!npcExists(record->name) || CanNpcEnterScenario(record->name))
            candidate->availability = 1;
        else
            candidate->availability = -1;
#else
        if (npcExists(record->name))
            candidate->availability = CanNpcEnterScenario(record->name) ? 1 : -1;
        else if (record->savedStateIndex >= 0)
            candidate->availability = 1;
#endif
    }
}
#endif

// @verified - d
void ExpandFreeTalkRecord(const std::byte *source, ScenarioFreeTalkCharacter *record) {
    const std::uint32_t *const words = reinterpret_cast<const std::uint32_t *>(source);
    record->source = source;
    record->name = shen_name(words[0]);
    record->voicePath = reinterpret_cast<const char *>(source + words[4]);
    record->script = source + words[5];
    record->lineTable = source + words[6];
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    record->locationCount = static_cast<std::uint8_t>(source[8]);
    record->participantCount = static_cast<std::uint8_t>(source[10]);
#else
    record->participantCount = static_cast<std::uint8_t>(source[8]);
    record->locationCount = static_cast<std::uint8_t>(source[10]);
#endif
    record->approachCount = static_cast<std::uint8_t>(source[9]);
    record->keyValueCount = static_cast<std::uint8_t>(source[11]);
    record->participants = source + words[8];
    record->locations = source + words[10];
    record->vectors = source + words[9];
    record->keyValues = source + words[11];
    record->savedStateIndex = 0;
    const char *path = std::strrchr(record->voicePath, '/');
    {
        if (!path)
            goto done;
        char c = *++path;
        if (c != 'F' && c != 'H' && c != 'Q' && c != 'K')
            goto done;
        c = *++path;
        if (c != '2')
            goto done;
        c = *++path;
        if (c < '0')
            goto done;
        if (c > '9')
            goto done;
        std::int32_t index = c - '0';
        index *= 100;
        c = *++path;
        if (c < '0')
            goto done;
        if (c > '9')
            goto done;
        index += (c - '0') * 10;
        c = *++path;
        if (c < '0')
            goto done;
        if (c > '9')
            goto done;
        index += c - '0';
        if (index < static_cast<std::int32_t>(kSavedFreeTalkStateCount))
            record->savedStateIndex = static_cast<std::uint16_t>(index);
    }
done:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::int16_t savedIndex;
    record->state = (savedIndex = record->savedStateIndex) ? &g_savedFreeTalkStates[static_cast<std::uint16_t>(savedIndex)] : &record->localState.saved;
    record->executionState = 1;
#else
    record->state = record->savedStateIndex > 0 ? &g_savedFreeTalkStates[record->savedStateIndex] : &record->localState.saved;
    record->executionState = record->state->flags & 0x10U ? 3 : 1;
#endif
    record->selection = -1;
    *reinterpret_cast<std::uint32_t *>(&record->localState.saved.flags) |= 4U;
    record->commandState = 0;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool IsActiveScenarioCameraSuppressed() {
    const ScenarioFreeTalkCharacter *const record = FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter);
    if (record) {
        if ((record->flags >> ScenarioTalkSuppressCameraBit) & 1)
            return true;
        return false;
    }
    return false;
}
#endif

// @verified - d
std::int32_t VisitScntBranch(const std::byte *target) {
    std::int32_t index;
    for (index = 0; index < scntBranchCount; ++index)
        if (target == scntBranchTargets[index])
            break;
    if (index < scntBranchCount) {
        scntBranchRepeated = 1;
    } else {
        if (scntBranchCount > 99) {
            for (index = 1; index < scntBranchCount; ++index)
                scntBranchTargets[index - 1] = scntBranchTargets[index];
            --scntBranchCount;
        }
        scntBranchTargets[scntBranchCount++] = target;
    }
    return scntBranchRepeated;
}
// @verified - d
void ResetScntBranchHistory() {
    scntBranchCount = 0;
    scntBranchRepeated = 0;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#define SCENARIO_EVENT_STORAGE (reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext))
struct ScenarioCameraPacketHeader {
    std::uint8_t kind, retained01, retained02, flags;
};
#define SCENARIO_PACKET_HEADER(packet) (reinterpret_cast<ScenarioCameraPacketHeader *>(packet))

static inline shen_name ScenarioPlayerName() {
    return scenGetCharaName(g_scenarioEventContext->scenarioTask,
        static_cast<const Character *>(reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask))->ryo));
}

// @verified - d
const std::byte *scenBuildDialogueCues(ScenarioFreeTalkCharacter *record, const std::byte *cursor) {
    ConversationDialogueRecord *packet;
    std::uint8_t *packetBytes;
    shen_name previousSpeaker = 0, speaker = 0, name, listener = 0;
    std::int32_t flags = 0, approachUsed = 0, speakerLetter = 0;
    float time, unattachedTime, duration;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::int32_t speechPitch = static_cast<std::int8_t>(record->commandState);
#endif
    ScenarioDialogueCue *cue;
    std::int32_t operand, index;
    unattachedTime = time = 0.0f;
    if (record->participants) {
        if (ScenarioSpeakerLetter())
            speaker = ResolveScenarioParticipant(reinterpret_cast<const shen_name *>(record->participants)[ScenarioSpeakerLetter() - 'A'], record);
        if (ScenarioListenerLetter())
            listener = ResolveScenarioParticipant(reinterpret_cast<const shen_name *>(record->participants)[ScenarioListenerLetter() - 'A'], record);
    }
    g_scenarioEventContext->flags &= ~4U;
    packet = g_scenarioCameraRecords;
    cue = SCENARIO_CUE_CURSOR = g_scenarioDialogueCues;
    ResetScntBranchHistory();
    for (;;) {
        const std::uint8_t opcode = *cursor++;
        switch (opcode & 0xf0) {
        case 0x00:
            ++cursor;
            continue;
        case 0x20:
            operand = ((opcode & 15) << 8) | *cursor++;
            if (!record->dialogue.firstLine)
                record->dialogue.firstLine = record->lineTable + operand * 16;
            break;
        case 0x30: {
            cue->triggerTime = time;
            const std::int32_t code = (opcode << 8) | *cursor++;
            cue->speaker = code;
            cue->payload = 0;
            index = code & 0xfff;
            if (static_cast<std::uint32_t>(index - 20) < 10 || static_cast<std::uint32_t>(index - 217) < 30 || static_cast<std::uint32_t>(index - 120) < 10) {
                g_scenarioEventContext->flags |= ScenarioForceActivation;
                flags |= 2;
                if (static_cast<std::uint32_t>(index - 20) < 10)
                    index -= 20;
                else if (static_cast<std::uint32_t>(index - 217) < 30)
                    index -= 207;
                else
                    index -= 120;
                camCtrlSetConversationLookTarget(index >= 0 && index < static_cast<std::int8_t>(
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                        record->participantCount
#else
                        record->locationCount
#endif
                    ) ?
                        reinterpret_cast<const Vector3 *>(record->locations) + index :
                        &g_scenarioDefaultLookLocation);
            } else if (index == 10)
                flags |= 8;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            else if (index == 207)
                g_scenarioPlayerLookTargetPending = 1;
#endif
            ++cue;
            if (packet != g_scenarioCameraRecords) {
                packet[-1].duration += 0.033333335f;
                time += 0.033333335f;
            }
            continue;
        }
        case 0x40:
            operand = ((opcode & 15) << 8) | *cursor++;
            if (!g_scntExpressionResult) {
                if (operand & 0x800)
                    operand |= 0xfffff000;
                cursor += operand;
            }
            continue;
        case 0x50:
            operand = ((opcode & 15) << 8) | *cursor++;
            if (operand & 0x800)
                operand |= 0xfffff000;
            cursor += operand;
            if (VisitScntBranch(cursor))
                goto done;
            continue;
        case 0x60:
        case 0x70:
            cue->triggerTime = time;
            cue->speaker = (opcode << 8) | *cursor++;
            cue->payload = 0;
            ++cue;
            continue;
        case 0x80:
            operand = *cursor++ << 8;
            operand += *cursor++;
            operand += (opcode & 15) << 16;
            if (operand & 0x80000)
                operand |= 0xfff00000;
            record->runtime.returnCursor = cursor;
            cursor += operand;
            continue;
        case 0x90:
            ++cursor;
            if (!(record->flags & (ScenarioTalkInterrupted | ScenarioTalkSavedScript)) && !record->localState.requestedRoot) {
                record->flags |= ScenarioTalkResumeReached;
                record->state->resumeOffsets[2] =
                    static_cast<std::uint16_t>(reinterpret_cast<std::int32_t>(cursor) - reinterpret_cast<std::int32_t>(record->script));
                record->runtime.pendingCursor = 0;
            }
            continue;
        case 0xa0:
            operand = *cursor++;
            cue->triggerTime = time;
            cue->speaker = (opcode << 16) | (operand << 8) | *cursor++;
            cue->payload = 0;
            ++cue;
            continue;
        case 0xb0:
            switch (opcode & 15) {
            case 0:
                cue->triggerTime = time;
                cue->speaker = opcode;
                cue->retained0c = (cursor[3] << 24) | (cursor[2] << 16) | (cursor[1] << 8) | cursor[0];
                cue->payload = 0;
                cursor += 4;
                ++cue;
                continue;
            case 1:
                cue->triggerTime = time;
                cue->speaker = opcode;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                cue->retained0c = *cursor++;
#else
                speechPitch = static_cast<std::int8_t>(*cursor++);
                cue->retained0c = speechPitch;
#endif
                cue->payload = 0;
                ++cue;
                continue;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            case 2:
                cue->triggerTime = time;
                cue->speaker = opcode;
                cue->retained0c = 1;
                cue->payload = 0;
                ++cue;
                continue;
#endif
            }
            continue;
        case 0xc0:
            switch (opcode & 15) {
            case 1:
                ScenarioSpeakerLetter() = *cursor++;
                continue;
            case 2:
                ScenarioListenerLetter() = *cursor++;
                continue;
            case 3:
                reinterpret_cast<std::uint8_t *>(&record->retained08)[0] = *cursor++;
                continue;
            case 4:
                reinterpret_cast<std::uint8_t *>(&record->retained08)[1] = *cursor++;
                continue;
            case 5:
                reinterpret_cast<std::uint8_t *>(&record->retained08)[2] = *cursor++;
                continue;
            case 6:
                reinterpret_cast<std::uint8_t *>(&record->retained08)[3] = *cursor++;
                continue;
            case 7:
                record->selection = static_cast<std::int8_t>(*cursor++);
                continue;
            }
            ++cursor;
            continue;
        case 0xd0:
            operand = *cursor++ << 8;
            operand += *cursor++;
            operand += (opcode & 15) << 16;
            if (operand & 0x80000)
                operand |= 0xfff00000;
            cursor += operand;
            if (VisitScntBranch(cursor))
                goto done;
            continue;
        case 0xe0:
            operand = *cursor++;
            if (opcode == 0xe0) {
                index = static_cast<std::int32_t>(dc::sdk::RandomFloat() * static_cast<float>(operand));
                if (SCENARIO_EVENT_STORAGE->randomSelectionCount < 3 &&
                    SCENARIO_EVENT_STORAGE->randomSelections[SCENARIO_EVENT_STORAGE->randomSelectionCount] == static_cast<std::uint32_t>(index)) {
                    if (!index)
                        index = operand;
                    --index;
                }
                if (SCENARIO_EVENT_STORAGE->randomSelectionCount < 3) {
                    SCENARIO_EVENT_STORAGE->randomSelections[SCENARIO_EVENT_STORAGE->randomSelectionCount] = index;
                    ++SCENARIO_EVENT_STORAGE->randomSelectionCount;
                }
                for (; index; --index) {
                    operand = ((cursor[0] & 15) << 8) | cursor[1];
                    cursor += operand + 2;
                }
                continue;
            }
            cursor -= 2;
            goto done;
        case 0xf0:
            if (opcode == 0xfc) {
                cue->triggerTime = time;
                cue->speaker = 0xfc00;
                cue->payload = 0;
                ++cue;
                continue;
            }
            if (opcode >= 0xf6 && opcode <= 0xf8)
                flags |= 4;
            else
                switch (opcode) {
                case 0xf0:
                    cursor = DecodeScntExpression(cursor, record);
                    continue;
                case 0xf1:
                case 0xfd:
                    continue;
                case 0xf9:
                    if ((record->flags >> ScenarioTalkSavedScriptBit) & 1U) {
                        record->flags &= ~ScenarioTalkSavedScript;
                        cursor = record->runtime.savedCursor;
                        record->runtime.savedCursor = 0;
                        continue;
                    }
                    if (record->runtime.returnCursor) {
                        cursor = record->runtime.returnCursor;
                        record->runtime.returnCursor = 0;
                        continue;
                    }
                    break;
                case 0xff:
                    break;
                }
            --cursor;
            goto done;
        default:
            --cursor;
            goto done;
        }
        const std::byte *const line = record->lineTable + operand * 16;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (record->selectedApproachPoint && !approachUsed) {
            approachUsed = 1;
            speaker = shen_name(SHEN_NAME4('$', 'f', 'r', 'e'));
            listener = ScenarioPlayerName();
            SetCharacterWorldPosition(g_scenarioEventContext->freeTalkCharacter, record->selectedApproachPoint);
        }
        if (speaker)
            name = speaker;
        else {
            speakerLetter = static_cast<std::int8_t>(line[8]);
            if (record->participants)
                name = ResolveScenarioParticipant(reinterpret_cast<const shen_name *>(record->participants)[speakerLetter - 'A'], record);
            else
                name = 0;
        }
        if (!name) {
            if (speakerLetter == 'A')
                name = ScenarioPlayerName();
            else
                name = record->name;
        }
#endif
        if (*reinterpret_cast<const float *>(line + 12) != 0.0f)
            duration = *reinterpret_cast<const float *>(line + 12) + 0.5f;
        else
            duration = (static_cast<float>(static_cast<std::int32_t>(
                            std::strlen(reinterpret_cast<const char *>(record->source) + *reinterpret_cast<const std::int32_t *>(line)))) *
                               scenarioLineLetterFrames * 0.5f +
                           scenarioLineBaseFrames) /
                30.0f;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (speechPitch && !ScenarioCharacterIsRyo(name))
            duration *= fast_powf_approx(2.0f, -static_cast<float>(speechPitch) / 12.0f);
#endif
        packetBytes = reinterpret_cast<std::uint8_t *>(packet);
        packetBytes[3] = flags;
        packetBytes[0] = 4;
        packetBytes[1] = 1;
        packetBytes[2] = 1;
        packet->duration = duration;
        cue->triggerTime = time;
        cue->speaker = cue->retained0c = CHARACTER_NAME_NULL;
        cue->payload = line;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (record->selectedApproachPoint && !approachUsed) {
            approachUsed = 1;
            speaker = shen_name(SHEN_NAME4('$', 'f', 'r', 'e'));
            listener = ScenarioPlayerName();
            SetCharacterWorldPosition(g_scenarioEventContext->freeTalkCharacter, record->selectedApproachPoint);
        }
        if (speaker)
            name = speaker;
        else {
            speakerLetter = static_cast<std::int8_t>(line[8]);
            name = 0;
            if (record->participants)
                name = ResolveScenarioParticipant(reinterpret_cast<const shen_name *>(record->participants)[speakerLetter - 'A'], record);
        }
        if (!name) {
            if (speakerLetter == 'A')
                name = ScenarioPlayerName();
            else
                name = record->name;
        }
#endif
        if (name == previousSpeaker) {
            cue->speaker = name;
            packet[-1].duration += duration;
            SCENARIO_PACKET_HEADER(packet - 1)->flags |= flags;
        } else {
            shen_name addressed;
            if (listener)
                addressed = listener;
            else if (!previousSpeaker) {
                if (name != record->name) {
                    addressed = record->name;
                    if (!ResolveScenarioTalkCharacter(addressed) && record->participants)
                        for (index = 0; index < static_cast<std::int8_t>(
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                                record->locationCount
#else
                                record->participantCount
#endif
                            ); ++index)
                            if (reinterpret_cast<const shen_name *>(record->participants)[index] &&
                                ResolveScenarioParticipant(reinterpret_cast<const shen_name *>(record->participants)[index], record) != name) {
                                addressed = ResolveScenarioParticipant(reinterpret_cast<const shen_name *>(record->participants)[index], record);
                                break;
                            }
                } else
                    addressed = ScenarioPlayerName();
            } else
                addressed = previousSpeaker;
            packet->speaker = ResolveScenarioTalkCharacter(name);
            packet->listener = ResolveScenarioTalkCharacter(addressed);
            if (packet->speaker && packet->listener) {
                if (packet == g_scenarioCameraRecords) {
                    packet->duration += unattachedTime;
                    SCENARIO_PACKET_HEADER(packet)->flags |= flags;
                }
                if (packet < g_scenarioCameraRecords + 23) {
                    ++packet;
                    cue->speaker = name;
                    cue->retained0c = addressed;
                } else {
                    packet[-1].duration += duration;
                    SCENARIO_PACKET_HEADER(packet - 1)->flags |= flags;
                }
            } else if (packet == g_scenarioCameraRecords)
                unattachedTime += duration;
            else {
                packet[-1].duration += duration;
                SCENARIO_PACKET_HEADER(packet - 1)->flags |= flags;
            }
        }
        ++cue;
        previousSpeaker = name;
        listener = 0;
        speaker = 0;
        speakerLetter = 0;
        flags = 0;
        time += duration;
    }
done:
    ScenarioSpeakerLetter() = ScenarioListenerLetter() = 0;
    packetBytes = reinterpret_cast<std::uint8_t *>(packet);
    packetBytes[3] = flags | 1;
    packetBytes[0] = 2;
    packetBytes[1] = 0;
    packetBytes[2] = 0;
    __builtin_memcpy(&packet->duration, &time, sizeof(float));
    packetBytes += offsetof(ConversationDialogueRecord, speaker);
    *reinterpret_cast<Character **>(packetBytes) = 0;
    packetBytes += sizeof(Character *);
    *reinterpret_cast<Character **>(packetBytes) = 0;
    cue->triggerTime = time;
    cue->payload = 0;
    cue->speaker = cue->retained0c = 0;
    if ((SCENARIO_PACKET_HEADER(g_scenarioCameraRecords)->flags & 1) == 0 && ((record->flags >> 1) & 1U) == 0 && record->localState.requestedRoot != 3 &&
        record->localState.requestedRoot != 4)
        g_scenarioEventContext->flags |= 4U;
    return cursor;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
#define SCENARIO_LIP_CLIP (reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->lipClip)
static void BuildScenarioLipSequence(ScenarioFreeTalkCharacter *record) {
    const float duration = *reinterpret_cast<const float *>(record->dialogue.firstLine + 12);
    std::int32_t count;
    if (duration != 0.0f)
        count = static_cast<std::int32_t>(duration * 60.0f * 0.125f);
    else
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        count = std::strlen(reinterpret_cast<const char *>(record->source) + *reinterpret_cast<const std::int32_t *>(record->dialogue.firstLine)) >> 2;
#else
        count = std::strlen(reinterpret_cast<const char *>(record->source) + *reinterpret_cast<const std::int32_t *>(record->dialogue.firstLine)) / 2 + 1;
#endif
    if (count > 37)
        count = 37;
    SCENARIO_LIP_CLIP[0] = 0;
    SCENARIO_LIP_CLIP[1] = 10;
    std::int32_t index = 2;
    while (index < count * 2) {
        SCENARIO_LIP_CLIP[index] = static_cast<std::int16_t>(dc::sdk::RandomFloat() * 6.0f);
        SCENARIO_LIP_CLIP[index + 1] = 8;
        index += 2;
    }
    SCENARIO_LIP_CLIP[index] = 0;
    SCENARIO_LIP_CLIP[index + 1] = 10;
    SCENARIO_LIP_CLIP[index + 2] = -1;
}
#undef SCENARIO_LIP_CLIP
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static const std::byte *FindScenarioIndexedSection(ScenarioFreeTalkCharacter *record, std::int32_t section) {
    const std::byte *cursor = record->script;
    std::int32_t index = 0;
    std::uint8_t opcode;
    std::uint32_t length;
    while (1) {
        opcode = *cursor++;
        if ((opcode & 0xf0U) != 0x10U)
            continue;
        length = ((opcode & 15U) << 8) | *cursor++;
        if (index == section) {
            cursor -= 2;
            break;
        }
        ++index;
        cursor += length;
    }
    return cursor;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t CanSkipScenarioLine(ScenarioFreeTalkCharacter *record) {
    if (record) {
        if (!GetS2DialogueMode())
            return 0;
        if (scenarioLineHoldFrames > 0)
            return 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (((g_scenarioEventContext->flags >> 10U) & 1U) == 0)
#endif
            return 1;
    }
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static const std::byte *AdvanceScenarioCharacterCommandStream(ScenarioFreeTalkCharacter *record) {
    const std::byte *cursor;
    std::uint8_t opcode;
    std::int32_t operand, low;
    g_scenarioSelectionCount = 0;
    ResetScntBranchHistory();
    cursor = record->script;
    do {
        opcode = *cursor++;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (opcode < 0x80) {
#else
        if (static_cast<std::int8_t>(opcode) >= 0) {
#endif
            operand = ((opcode & 15) << 8) + *cursor++;
            switch (opcode & 0xf0) {
            case 0x00:
                continue;
            case 0x10:
                return cursor;
            case 0x40:
                if (!g_scntExpressionResult) {
                    if (operand & 0x800)
                        operand |= 0xfffff000;
                    cursor += operand;
                }
                continue;
            case 0x50:
                if (operand & 0x800)
                    operand |= 0xfffff000;
                cursor += operand;
                if (VisitScntBranch(cursor))
                    return 0;
                continue;
            }
            return 0;
        } else if (opcode < 0xe0) {
            low = opcode & 15;
            switch (opcode & 0xf0) {
            case 0xa0:
                operand = *cursor++;
                g_scenarioQueuedFaceLooks[g_scenarioSelectionCount++] = (opcode << 16) | (operand << 8) | *cursor++;
                continue;
            case 0xb0:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                if (low == 1) {
                    record->commandState = *cursor++;
                    continue;
                }
                return 0;
#else
                switch (low) {
                case 1:
                    record->commandState = *cursor++;
                    continue;
                case 2:
                    record->state->flags |= 0x20U;
                    continue;
                default:
                    return 0;
                }
#endif
            case 0xd0:
                operand = *cursor++ << 8;
                operand += *cursor++;
                operand += low << 16;
                if (operand & 0x80000)
                    operand |= 0xfff00000;
                cursor += operand;
                if (VisitScntBranch(cursor))
                    return 0;
                continue;
            }
            return 0;
        } else {
            switch (opcode) {
            case 0xf0:
                cursor = DecodeScntExpression(cursor, record);
                continue;
            case 0xf1:
                continue;
            case 0xf2:
            case 0xf3:
            case 0xff:
            default:
                return 0;
            }
        }
    } while (1);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static inline void ResolveScenarioChoiceSlot(ScenarioFreeTalkCharacter *record) {
    std::int32_t slot;
    for (slot = 0; slot < 4; ++slot)
        if (scenarioChoiceIds[slot] == static_cast<std::uint16_t>(record->dialogueFlagId))
            break;
    if (slot >= 4)
        record->dialogueFlagId = 0;
    else {
        g_scenarioSelectedFollowFlag = static_cast<std::uint16_t>(record->dialogueFlagId);
        record->dialogueFlagId = static_cast<std::int16_t>(slot + 1);
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t AreScenarioParticipantsPresent(const ScenarioFreeTalkCharacter *record) {
    if (record->participants) {
        if (!(record->state->flags & 0x20U))
            return 1;
        for (std::int32_t index = 0; index < static_cast<std::int8_t>(record->participantCount); ++index) {
            const shen_name name = ResolveScenarioParticipant(reinterpret_cast<const shen_name *>(record->participants)[index], record);
            if (name && !ScenarioCharacterIsRyo(name)) {
                const shen_name *admitted = g_scenarioCharacterAdmissionNames;
                for (;;) {
                    if (!*admitted)
                        return 0;
                    if (*admitted == name)
                        break;
                    ++admitted;
                }
            }
        }
    }
    return 1;
}
#endif

// @verified - d
void RecordScenarioTalkOccurrence(std::uint16_t index) {
    if (index < 512) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (g_combatStatistics.scenarioTalkOccurrences[index] < 255)
            ++g_combatStatistics.scenarioTalkOccurrences[index];
#else
        if (g_scenarioTalkOccurrences[index] < 255)
            ++g_scenarioTalkOccurrences[index];
#endif
        RecordScenarioTalkGroup(index);
        RecordRecentScenarioTalk(index);
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t IsScenarioNpcFollowingPlayer(shen_name name) {
    if (!name)
        return 0;
    if (npcExists(name)) {
        if (QueryNpcRouteLiveState(name) == 10)
            return 1;
        switch (static_cast<std::int32_t>(name)) {
        case SHEN_NAME4('R', 'E', 'N', '_'):
            return EV_GetShenmueFlag(0x305) || EV_GetShenmueFlag(0x342);
        case SHEN_NAME4('W', 'O', 'N', '_'):
            return EV_GetShenmueFlag(0x2de);
        case SHEN_NAME4('S', 'Y', 'E', '_'):
            return EV_GetShenmueFlag(0x105);
        case SHEN_NAME4('S', 'A', 'M', '_'):
            return EV_GetShenmueFlag(0x375);
        case SHEN_NAME4('L', 'L', 'Y', '_'):
            return EV_GetShenmueFlag(0x377);
        case SHEN_NAME4('Y', 'U', 'A', '_'):
            return EV_GetShenmueFlag(0x115);
        }
    }
    return 0;
}
#endif

void BeginScenarioTalkSession(ScenarioFreeTalkCharacter *record) {
    std::int32_t index;
    if (((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) == 0)
        g_scenarioFaceForwardMode = g_scenarioFacingCommandsIssued = g_scenarioPlayerFacingIssued = g_scenarioNpcFacingIssued =
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            g_scenarioPlayerLookTargetPending =
#endif
            g_scenarioSuppressPlayerFacing = g_scenarioSuppressNpcFacing = 0;
    g_freeTalkVisibleCharacters[0] = 0;
    g_freeTalkVisibleCharacters[1] = 0;
    g_freeTalkVisibleCharacters[2] = 0;
    g_freeTalkVisibleCharacters[3] = 0;
    g_freeTalkVisibleCharacters[4] = 0;
    g_freeTalkVisibleCharacters[5] = 0;
    g_freeTalkVisibleCharacters[6] = 0;
    g_freeTalkVisibleCharacters[7] = 0;
    g_scenarioParticipantFaceLooks[0] = 0;
    g_scenarioParticipantFaceLooks[1] = 0;
    g_scenarioParticipantFaceLooks[2] = 0;
    g_scenarioParticipantFaceLooks[3] = 0;
    g_scenarioParticipantFaceLooks[4] = 0;
    g_scenarioParticipantFaceLooks[5] = 0;
    g_scenarioParticipantFaceLooks[6] = 0;
    g_scenarioParticipantFaceLooks[7] = 0;
    BeginScenarioPlayerPresentation();
    g_scenarioEventContext->flags = (g_scenarioEventContext->flags | ScenarioConversationActive) & ~ScenarioForceActivation;
    record->flags &= ~ScenarioTalkPresentationActive;
    record->flags &= ~ScenarioTalkPromptClockStarted;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    record->flags &= ~ScenarioTalkAllowUnforcedActivation;
#endif
    record->selection = -1;
    record->flags &= ~ScenarioTalkAllowVoiceOverlap;
    record->runtime.pendingCursor = 0;
    for (index = 0; index < (record->voicePath - reinterpret_cast<const char *>(record->participants)) / 4; ++index) {
        g_freeTalkVisibleCharacters[index] = ResolveScenarioParticipant(reinterpret_cast<const shen_name *>(record->participants)[index], record);
        if (!g_freeTalkVisibleCharacters[index])
            continue;
        Character *const character = ResolveScenarioTalkCharacter(g_freeTalkVisibleCharacters[index]);
        if (character) {
            SelectCharacterFacialNode(character, 1);
            SetFaceFlagsForChara(character, 0);
            SetHighModelAndFaceFlagsForChara(character, 0, 10, 1.0f);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            ResetScenarioCharacterFacialClip(character);
#endif
            CharacterHandComponent *hand = AllocateHNDR(character);
            if (hand)
                SetCharacterHandRegionEnabled(hand, 1, 0, -1);
            hand = AllocateHNDL(character);
            if (hand)
                SetCharacterHandRegionEnabled(hand, 1, 0, -1);
            if (ScenarioCharacterIsRyo(g_freeTalkVisibleCharacters[index]) && hand && GetInternalFlag(123))
                ParseHandPoseCommand(*hand, reinterpret_cast<std::byte *>(scenarioInitialHandPose), 0);
        }
        if (!ScenarioCharacterIsRyo(g_freeTalkVisibleCharacters[index]) &&
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            !SCENARIO_AUTHOR_CONTROL_ACTIVE)
#else
            ((g_scenarioEventContext->flags >> ScenarioAuthorControlBit) & 1U) == 0)
#endif
            BeginNpcSpecialMotion(g_freeTalkVisibleCharacters[index]);
    }
    g_freeTalkVisibleCharacterCount = index;
    for (index = 0; index < g_scenarioSelectionCount; ++index)
        ApplyScenarioFaceLook(g_scenarioQueuedFaceLooks[index]);
    g_scenarioSelectionCount = 0;
    g_scenarioSubtitleHoldFrames = 0;
    g_scenarioLookTargetActive = 0;
    g_scenarioSelectedFollowFlag = -1;
    if (g_scenarioRetainedState950) {
        SetScenarioFollowCharacter(shen_name());
        g_scenarioRetainedState950 = 0;
    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!IsScenarioNpcFollowingPlayer(record->name))
        SetScenarioFollowCharacter(shen_name());
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void EndScenarioTalkSession(ScenarioFreeTalkCharacter *record) {
    record->flags &= ~ScenarioTalkPresentationActive;
    g_scenarioRetainedLookTarget = -1;
    record->flags |= ScenarioTalkWaitFollow;
    record->runtime.followFrames = 0;
    QueueScenarioRecordAction(record, -8);
    ConsumeScenarioCameraRestoreRequest();
    ReleaseScenarioTalkInput();
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (g_scenarioSubtitleHoldFrames < 0) {
        record->state->flags |= 4U;
        record->state->flags |= 1U;
        record->state->flags &= ~2U;
        record->state->flags &= ~8U;
        record->state->flags &= ~16U;
    }
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static inline void SetScenarioCurrentSpeaker(ScenarioFreeTalkCharacter *record) {
    record->state->flags &= 0xfffbU;
    if (SCENARIO_LINE_CONTEXT->lastSpeaker != record->name) {
        ScenarioFreeTalkCharacter *const previous = FindScenarioFreeTalkCharacter(SCENARIO_LINE_CONTEXT->lastSpeaker);
        if (previous)
            previous->state->flags |= 4U;
        SCENARIO_LINE_CONTEXT->lastSpeaker = record->name;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void scenExecuteRecord(ScenarioFreeTalkCharacter *record) {
    if (!record)
        return;
    if (record->runtime.pendingCursor && cvsGet())
        record->runtime.pendingCursor = 0;
    g_scenarioEventContext->flags |= ScenarioRecordExecuting;
    const std::uint32_t rootRequested = record->localState.requestedRoot != 0;
    const std::uint32_t rootRequestedBit = rootRequested & 1U;
    const std::uint32_t rootRequestedFlag = rootRequestedBit << ScenarioRootRequestedBit;
    g_scenarioEventContext->flags = (g_scenarioEventContext->flags & ~ScenarioRootRequested) | rootRequestedFlag;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    record->flags &= ~ScenarioTalkAlreadyActivated;
#else
    if ((record->flags & (ScenarioTalkBinaryPrompt | ScenarioTalkChoicePrompt | ScenarioTalkLinkedPrompt)) && plymGetPartyAuthorStatus(record->name) > 0)
        speakSetFlagTo(300);
    record->flags &= ~(ScenarioTalkPlayerUnavailable | ScenarioTalkAlreadyActivated | ScenarioTalkParticipantsAbsent | ScenarioTalkActivationBlocked);
#endif
    reinterpret_cast<std::uint16_t &>(record->dialogueFlagId) = 0xffffU;
    if ((record->flags >> 3) & 1U) {
        if (!IsCtrlSpeakIconInactive()) {
            if (record->localState.requestedRoot != 4)
                return;
        } else {
            record->flags &= ~ScenarioTalkChoicePending;
            record->dialogueFlagId = shenGetCtrlSpeakIconFlag();
            if (static_cast<std::uint16_t>(record->dialogueFlagId) == 0xffffU)
                record->dialogueFlagId = 0;
        }
    }
    if ((record->flags >> 4) & 1U) {
        if (!IsCtrlSpeakIconInactive()) {
            if (record->localState.requestedRoot != 4)
                return;
        } else {
            record->flags &= ~ScenarioTalkChoicePending;
            record->dialogueFlagId = shenGetCtrlSpeakIconFlag();
            if (static_cast<std::uint16_t>(record->dialogueFlagId) == 0xffffU)
                record->dialogueFlagId = 0;
        }
    }
    if ((record->flags >> 2) & 1U) {
        if (!IsCtrlSpeakIconInactive()) {
            if (record->localState.requestedRoot != 4)
                return;
        } else {
            record->flags &= ~ScenarioTalkChoicePending;
            const std::uint8_t answer = shenGetCtrlSpeakIconFlag();
            if (!answer)
                record->dialogueFlagId = 1;
            else if (answer == 1)
                record->dialogueFlagId = 0;
            else
                record->dialogueFlagId = answer;
            if (static_cast<std::uint16_t>(record->dialogueFlagId) == 0xffffU)
                return;
        }
    }
    if ((record->flags >> 5) & 1U) {
        const LegacyInputSlot *const input = ctrlGetPadInputBuffer0(g_scenarioEventContext->padControlData);
        if (scenarioPromptFrames++ >= 180 || (input && (input->pressedPriority & 0x400U)))
            record->dialogueFlagId = 1;
        else if (!input || (input->pressedPriority & 0x200U) || (input->held & 0xf0c0U) ||
            *reinterpret_cast<const std::uint16_t *>(&input->leftStickX) != 0x8080U)
            record->dialogueFlagId = 0;
        else {
            Vector3 position;
            charaGetMotWorldPos(ctrlGetScenarioChara(record->name), 5, &position);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            g_scenarioTalkPromptResumed = 0;
#endif
            RegisterButtonMediation(shen_name(SHEN_NAME4('B', 'T', 'F', 'T')), &position, 0x10005U);
            return;
        }
    }
    if (((g_scenarioEventContext->flags >> 3) & 1U) && ((g_scenarioEventContext->flags >> 2) & 1U))
        camCtrlHoldConversationShot((g_scenarioEventContext->flags >> 4) & 1U);
    while (record->flags & (ScenarioTalkWaitAction | ScenarioTalkWaitStart | ScenarioTalkWaitFollow | ScenarioTalkWaitEnd)) {
        std::uint32_t acknowledgement[2];
        if (ReadScenarioAcknowledgement(acknowledgement) < 1) {
            if ((record->flags >> ScenarioTalkWaitActionBit) & 1U)
                ++record->runtime.actionFrames;
            if ((record->flags >> ScenarioTalkWaitStartBit) & 1U)
                ++record->runtime.startFrames;
            if ((record->flags >> ScenarioTalkWaitFollowBit) & 1U)
                ++record->runtime.followFrames;
            if ((record->flags >> ScenarioTalkWaitEndBit) & 1U)
                ++record->runtime.endFrames;
            if (record->runtime.actionFrames >= 30) {
                acknowledgement[0] = record->name;
                acknowledgement[1] = static_cast<std::uint32_t>(-10);
            } else if (record->runtime.startFrames >= 30) {
                acknowledgement[0] = record->name;
                acknowledgement[1] = static_cast<std::uint32_t>(-1);
            } else if (record->runtime.endFrames >= 30) {
                acknowledgement[0] = record->name;
                acknowledgement[1] = static_cast<std::uint32_t>(-2);
            } else if (record->runtime.followFrames >= 30) {
                acknowledgement[0] = record->name;
                acknowledgement[1] = static_cast<std::uint32_t>(-8);
            } else
                return;
        }
        do {
            if (acknowledgement[0] != record->name)
                return;
            switch (static_cast<std::int32_t>(acknowledgement[1])) {
            case -1:
                record->flags &= ~ScenarioTalkWaitStart;
                record->runtime.startFrames = 0;
                break;
            case -2: {
                record->flags &= ~ScenarioTalkWaitEnd;
                record->runtime.endFrames = 0;
                const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
                mtwkUpdateWithPosition(charFindMotionwork(control->ryo), 0, 0);
                EndScenarioPlayerPresentation(3);
                break;
            }
            case -8:
                g_scenarioEventContext->flags &= ~ScenarioConversationActive;
                record->flags &= ~ScenarioTalkWaitFollow;
                record->runtime.followFrames = 0;
                if (record->localState.requestedRoot) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    record->state->flags |= 1U;
                    record->localState.requestedRoot = 6;
#else
                    record->executionState = 1;
                    record->localState.requestedRoot = 0;
#endif
                }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                break;
#else
                record->flags &= ~ScenarioTalkPromptClockStarted;
                return;
#endif
            case -10:
                record->flags &= ~ScenarioTalkWaitAction;
                record->runtime.actionFrames = 0;
                if ((record->flags >> ScenarioTalkLineBlockBit) & 1U) {
                    g_scenarioEventContext->flags |= 0x10U;
                    g_scenarioLineStartTicks = SCENARIO_FRAME_TICKS() - scenarioLinePauseTicks;
                }
                break;
            }
        } while (ReadScenarioAcknowledgement(acknowledgement) > 0);
    }
    if (
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        ((record->flags >> ScenarioTalkLineBlockBit) & 1U) &&
#endif
        (ctrlGetPadInputBuffer0(g_scenarioEventContext->padControlData)->pressedPriority & 0x200U) && CanSkipScenarioLine(record)) {
        const std::int32_t mode = GetS2DialogueMode();
        if (mode == 1 && ((g_scenarioEventContext->flags >> ScenarioLinePreparedBit) & 1U) == 0) {
            StopConversationBuffers(0);
            RequestForcedScenarioSubtitles(reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask))->scenarioTask);
            if (record->dialogue.dialoguePreparation) {
                const char *const text =
                    reinterpret_cast<const char *>(record->source) + *reinterpret_cast<const std::int32_t *>(record->dialogue.dialoguePreparation);
                shenPrepareDialogue(g_scenarioEventContext->scenarioTask, mode, text, record->dialogue.playerSpeaking);
                g_scenarioEventContext->flags |= ScenarioSubtitlesPrepared;
            }
            g_scenarioEventContext->flags |= ScenarioLinePrepared;
        } else {
            StopConversationBuffers(0);
            scenarioLineTimeOffset += SCENARIO_CUE_CURSOR->triggerTime - (SCENARIO_LINE_CLOCK() + scenarioLineTimeOffset);
            goto lineEnded;
        }
    } else if (scenarioLineHoldFrames > 0)
        --scenarioLineHoldFrames;
    if (record->localState.requestedRoot == 4 && static_cast<std::uint16_t>(record->dialogueFlagId) != 0xffffU) {
        record->flags &= ~ScenarioTalkCharacterActive;
        if ((record->flags >> ScenarioTalkLineBlockBit) & 1U) {
            StopConversationBuffers(0);
            scenarioLineTimeOffset += SCENARIO_CUE_CURSOR->triggerTime - (SCENARIO_LINE_CLOCK() + scenarioLineTimeOffset);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if ((g_scenarioEventContext->flags >> ScenarioSubtitlesPreparedBit) & 1U) {
                scenDestroySubtitles(g_scenarioEventContext->scenarioTask);
                g_scenarioEventContext->flags &= ~ScenarioSubtitlesPrepared;
            }
#else
            FinishScenarioSubtitles();
#endif
            goto blockEnded;
        }
    }
    if (((record->flags >> ScenarioTalkLineBlockBit) & 1U) == 0)
        goto stepProgram;
    if ((record->flags >> ScenarioTalkNextCueBit) & 1U) {
        record->flags &= ~ScenarioTalkNextCue;
        for (;;) {
            if (SCENARIO_CUE_CURSOR->payload) {
                bool requested = false;
                if ((record->flags >> ScenarioTalkWaitActionBit) & 1U)
                    return;
                SetScenarioCurrentSpeaker(record);
                if (g_freeTalkVisibleCharacterCount > 2 && !g_scenarioSuppressNpcFacing) {
                    if (!g_scenarioFacingCommandsIssued && !g_scenarioLookActive) {
                        std::int32_t count = g_freeTalkVisibleCharacterCount;
                        if (count > 4)
                            count = 4;
                        std::int32_t listener = 0, index = 0, speaker = 0;
                        for (; index < count; ++index) {
                            if (g_freeTalkVisibleCharacters[index] == SCENARIO_CUE_CURSOR->speaker)
                                speaker = index;
                            if (g_freeTalkVisibleCharacters[index] == SCENARIO_CUE_CURSOR->retained0c)
                                listener = index;
                        }
                        if (speaker != listener) {
                            if (speaker) {
                                if (speaker < listener)
                                    --listener;
                                QueueScenarioRecordAction(record, (speaker - 1) * 3 + 41 + listener);
                                QueueScenarioRecordAction(record, speaker + 139);
                            } else
                                QueueScenarioRecordAction(record, listener + 139);
                            for (index = 1; index < count; ++index)
                                if (index != speaker) {
                                    listener = speaker;
                                    if (listener > index)
                                        --listener;
                                    QueueScenarioRecordAction(record, (index - 1) * 3 + 41 + listener);
                                }
                            requested = true;
                        }
                    }
                } else {
                    if (!g_scenarioSuppressPlayerFacing && (!g_scenarioPlayerFacingIssued || (!g_scenarioFacingCommandsIssued && !g_scenarioLookActive))) {
                        QueueScenarioRecordAction(record, 140);
                        requested = true;
                    }
                    if (!g_scenarioSuppressNpcFacing && (!g_scenarioNpcFacingIssued || (!g_scenarioFacingCommandsIssued && !g_scenarioLookActive))) {
                        QueueScenarioRecordAction(record, 40);
                        requested = true;
                    }
                }
                if (requested || g_scenarioFaceForwardMode) {
                    if (requested)
                        g_scenarioFacingCommandsIssued = 1;
                    if (g_scenarioFaceForwardMode)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                        QueueScenarioRecordAction(record, 16);
#else
                        QueueScenarioRecordAction(record, -16);
#endif
                    g_scenarioEventContext->flags &= ~0x10U;
                    record->flags |= ScenarioTalkWaitAction;
                    record->runtime.actionFrames = 0;
                    scenarioLinePauseTicks = SCENARIO_FRAME_TICKS() - g_scenarioLineStartTicks;
                    return;
                }
                const std::byte *const payload = static_cast<const std::byte *>(SCENARIO_CUE_CURSOR->payload);
                record->dialogue.firstLine = payload;
                record->dialogue.dialoguePreparation = payload;
                const char *const source = reinterpret_cast<const char *>(record->source);
                const char *const text = source + *reinterpret_cast<const std::int32_t *>(payload);
                if (((record->flags >> ScenarioTalkAllowVoiceOverlapBit) & 1U) == 0) {
                    g_scenarioCurrentDialogue = 0;
                    const std::int32_t audioOffset = reinterpret_cast<const std::int32_t *>(payload)[1];
                    if (audioOffset) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                        g_scenarioCurrentDialogue = PlaySpeakerDialogue(source + audioOffset, SCENARIO_CUE_CURSOR->speaker);
#else
                        g_scenarioCurrentDialogue = PlaySpeakerDialogue(source + audioOffset, SCENARIO_CUE_CURSOR->speaker, text);
#endif
                        if (g_scenarioCurrentDialogue && record->commandState && !ScenarioCharacterIsRyo(SCENARIO_CUE_CURSOR->speaker))
                            SetScenarioDialoguePitch(g_scenarioCurrentDialogue, static_cast<std::int8_t>(record->commandState));
                    }
                    record->dialogue.playerSpeaking = ScenarioCharacterIsRyo(SCENARIO_CUE_CURSOR->speaker) != 0;
                    if (!g_scenarioCurrentDialogue) {
                        shenPrepareDialogue(g_scenarioEventContext->scenarioTask, 1, text, record->dialogue.playerSpeaking);
                        g_scenarioEventContext->flags |= ScenarioSubtitlesPrepared;
                    }
                    if (((g_scenarioEventContext->flags >> 3) & 1U) == 0) {
                        g_scenarioEventContext->flags |= 8U;
                        g_scenarioLineStartTicks = SCENARIO_FRAME_TICKS();
                        if ((g_scenarioEventContext->flags >> 2) & 1U) {
                            g_scenarioEventContext->flags |= 0x10U;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                            if (srchCheckFlags(6))
                                srchCheckFlags(2);
#endif
                            ActivateConversationCameraStream(g_scenarioCameraRecords);
                        }
                    }
                    if (!g_scenarioCurrentDialogue && SCENARIO_CUE_CURSOR->speaker) {
                        Character *const character = ResolveScenarioTalkCharacter(SCENARIO_CUE_CURSOR->speaker);
                        if (character) {
                            BuildScenarioLipSequence(record);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                            AssignFacialClip(
                                character, reinterpret_cast<const std::int16_t *>(reinterpret_cast<const std::byte *>(g_scenarioEventContext) + 0x38));
#else
                            AssignFacialClip(character, reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->lipClip);
#endif
                        }
                    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    g_scenarioEventContext->pendingFaceCharacter = SCENARIO_CUE_CURSOR->speaker;
#endif
                }
            } else {
                if (!SCENARIO_CUE_CURSOR->speaker)
                    return;
                if (SCENARIO_CUE_CURSOR->speaker == 0xb0U) {
                    g_scenarioSubtitleHoldFrames = -1;
                    if (RequestScenarioNpcSceneRoute(record->name, SCENARIO_CUE_CURSOR->retained0c)) {
                        ResumeNpcRouteAfterSceneChange(record->name);
                        SetScenarioFollowCharacter(record->name);
                    }
                } else if (SCENARIO_CUE_CURSOR->speaker == 0xb1U)
                    record->commandState = static_cast<std::uint8_t>(SCENARIO_CUE_CURSOR->retained0c);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                else if (SCENARIO_CUE_CURSOR->speaker == 0xb2U)
                    record->state->flags |= 0x20U;
#endif
                else if ((SCENARIO_CUE_CURSOR->speaker & 0xf00000U) == 0xa00000U)
                    ApplyScenarioFaceLook(SCENARIO_CUE_CURSOR->speaker);
                else if ((SCENARIO_CUE_CURSOR->speaker & 0xf000U) == 0x3000U) {
                    QueueScenarioRecordAction(record, SCENARIO_CUE_CURSOR->speaker & 0xfffU);
                    g_scenarioEventContext->flags &= ~0x10U;
                    record->flags |= ScenarioTalkWaitAction;
                    record->runtime.actionFrames = 0;
                    scenarioLinePauseTicks = SCENARIO_FRAME_TICKS() - g_scenarioLineStartTicks;
                } else if ((SCENARIO_CUE_CURSOR->speaker & 0xf000U) == 0x6000U)
                    ClearOrSetShenmueFlags(SCENARIO_CUE_CURSOR->speaker & 0xfffU, 1);
                else if ((SCENARIO_CUE_CURSOR->speaker & 0xf000U) == 0x7000U)
                    ClearOrSetShenmueFlags(SCENARIO_CUE_CURSOR->speaker & 0xfffU, 0);
                else if (SCENARIO_CUE_CURSOR->speaker == 0xfc00U) {
                    g_scenarioEventContext->flags &= ~0x10U;
                    record->flags |= ScenarioTalkWaitAction;
                    record->runtime.actionFrames = 0;
                    scenarioLinePauseTicks = SCENARIO_FRAME_TICKS() - g_scenarioLineStartTicks;
                    ++SCENARIO_CUE_CURSOR;
                    return;
                }
            }
            ++SCENARIO_CUE_CURSOR;
            if (SCENARIO_LINE_CLOCK() + scenarioLineTimeOffset < SCENARIO_CUE_CURSOR->triggerTime)
                break;
        }
        g_scenarioFacingCommandsIssued = 0;
        return;
    }
    if (SCENARIO_LINE_CLOCK() + scenarioLineTimeOffset < SCENARIO_CUE_CURSOR->triggerTime)
        return;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (g_scenarioCurrentDialogue && cvsHasValidConverseData(g_scenarioCurrentDialogue))
        StopConversationBuffers(g_scenarioCurrentDialogue);
#endif
lineEnded:
    if ((g_scenarioEventContext->flags >> ScenarioLinePreparedBit) & 1U) {
        g_scenarioEventContext->flags &= ~ScenarioLinePrepared;
        record->dialogue.dialoguePreparation = 0;
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if ((g_scenarioEventContext->flags >> ScenarioSubtitlesPreparedBit) & 1U) {
        scenDestroySubtitles(g_scenarioEventContext->scenarioTask);
        g_scenarioEventContext->flags &= ~ScenarioSubtitlesPrepared;
    }
#else
    FinishScenarioSubtitles();
#endif
    if (SCENARIO_CUE_CURSOR->speaker) {
        record->flags |= ScenarioTalkNextCue;
        scenarioLineHoldFrames = 15;
        return;
    }
blockEnded:
    record->flags &= ~ScenarioTalkLineBlock;
    record->flags &= ~ScenarioTalkSuppressCamera;
    if ((g_scenarioEventContext->flags >> 3) & 1U) {
        if ((g_scenarioEventContext->flags >> 2) & 1U)
            EndConversationCameraStream();
        g_scenarioEventContext->flags &= ~8U;
        g_scenarioEventContext->flags &= ~0x10U;
    }
stepProgram:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if ((record->state->flags & 4U) || record->localState.requestedRoot == 6) {
        if (record->localState.requestedRoot == 6)
            record->localState.requestedRoot = 0;
        else
            record->localState.retainedRootState = 0;
#else
    if (record->state->flags & 4U) {
        const std::uint32_t previousResumeBit = (static_cast<std::int16_t>(record->state->flags) >> 5) & 1U;
#endif
        if (record->state->flags & 1U) {
            record->state->resumeOffsets[0] = 0;
            record->state->flags &= 0xfffeU;
        }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        record->state->flags &= ~0x20U;
#endif
        const std::byte *const section = AdvanceScenarioCharacterCommandStream(record);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (section) {
#else
        if (!section) {
            record->executionState = 0;
            record->state->resumeOffsets[0] = 0;
            SetScenarioTalkCompletedCount(record, 0);
            SetScenarioTalkActivationCount(record, 0);
        } else {
#endif
            if (section - record->script != record->state->resumeOffsets[0]) {
                record->runtime.cursor = record->script;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                record->state->resumeOffsets[3] = 0;
#endif
                record->state->resumeOffsets[0] = section - record->script;
                record->state->resumeOffsets[2] = 0;
                record->state->resumeOffsets[1] = 0;
                SetScenarioTalkCompletedCount(record, 0);
                SetScenarioTalkActivationCount(record, 0);
                record->executionState = 0;
                record->flags &= ~ScenarioTalkResumeReached;
                scenStepRecordProgram(record);
                return;
            }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (previousResumeBit)
                record->state->flags |= 0x20U;
#else
        } else {
            record->executionState = 0;
            record->state->resumeOffsets[0] = 0;
            SetScenarioTalkCompletedCount(record, 0);
            SetScenarioTalkActivationCount(record, 0);
#endif
        }
    }
    if (record->executionState == 3 && !(record->state->flags & 4U)) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (record->name == CHARACTER_SHENHUA) {
#else
        if (record->name == SCENARIO_INTERNAL_CHARACTER) {
#endif
            record->state->flags |= 4U;
            record->state->flags |= 1U;
        }
        return;
    }
    if (record->executionState == 5 && ((record->flags >> 1) & 1U) == 0) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (UpdateSelectorMemo() || IsAnyItemSelectActive())
            return;
        if (plymIsSearchBlocked() && (((g_scenarioEventContext->flags >> ScenarioForceInteractionBit) & 1U) == 0))
            return;
        if (!AreScenarioParticipantsPresent(record))
            return;
#endif
        record->flags &= ~ScenarioTalkAllowVoiceOverlap;
        if (((record->flags >> ScenarioTalkPromptClockStartedBit) & 1U) == 0
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            || ((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) == 0
#endif
        ) {
            record->flags |= ScenarioTalkPromptClockStarted;
            scenarioPromptFrames = 0;
        }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (scenarioPromptFrames++ < 180 && record->localState.requestedRoot != 2 && record->localState.requestedRoot != 4 &&
#else
        if (((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) || scenarioPromptFrames < 30)
            ++scenarioPromptFrames;
        if (scenarioPromptFrames < 180 && record->localState.requestedRoot != 2 && record->localState.requestedRoot != 4 &&
#endif
            !btnCheck(shen_name(SHEN_NAME4('B', 'T', 'F', 'T'))) && !btnCheck(shen_name(SHEN_NAME4('B', 'T', 'M', 'T')))) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if ((record->flags >> ScenarioTalkPresentationActiveBit) & 1U) {
                if ((((g_scenarioEventContext->flags >> ScenarioForceActivationBit) & 1U) || ((record->flags >> ScenarioTalkResumeReachedBit) & 1U)) && GetParentMenu() == 7) {
                    g_scenarioEventContext->flags &= ~ScenarioForceActivation;
                    EndScenarioTalkSession(record);
                    return;
                }
                const LegacyInputSlot *const input = ctrlGetPadInputBuffer0(GetMapPadControlEntry());
                if ((!input || (input->pressedPriority & 0x200U) || (input->held & 0xf0c0U) ||
                    *reinterpret_cast<const std::uint16_t *>(&input->leftStickX) != 0x8080U) && GetParentMenu() == 7) {
                    EndScenarioTalkSession(record);
                    return;
                }
            }
#endif
            if (record->name) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                if (scenarioPromptFrames < 5)
                    return;
#endif
                Vector3 position;
                charaGetMotWorldPos(ctrlGetScenarioChara(record->name), 5, &position);
                const std::uint32_t ready = CanActivateScenarioCandidate() ? 4U : 0U;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                g_scenarioTalkPromptResumed = (record->flags >> ScenarioTalkResumeReachedBit) & 1U;
#else
                if ((record->flags >> ScenarioTalkResumeReachedBit) & 1U)
                    g_scenarioTalkPromptResumed = 1;
#endif
                scenarioHardBusy = 1;
                RegisterButtonMediation(shen_name(SHEN_NAME4('B', 'T', 'F', 'T')), &position, ready | 0x10001U);
                if (!record->localState.requestedRoot && (((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) == 0 || (record->state->flags & 2U)) &&
                    IsScenarioFollowPromptAvailable()) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    if (record->state->flags & 8U)
                        g_scenarioFollowPromptShown = 1;
#endif
                    RegisterButtonMediation(shen_name(SHEN_NAME4('B', 'T', 'M', 'T')), &position, ready | 0x80001U);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    if (static_cast<std::int32_t>(record->localState.retainedRootState) > 0)
                        g_scenarioFollowPromptShown = 1;
#endif
                }
            }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (((record->flags >> ScenarioTalkPresentationActiveBit) & 1U) == 0)
                return;
            if (((g_scenarioEventContext->flags >> ScenarioForceActivationBit) & 1U) || ((record->flags >> ScenarioTalkResumeReachedBit) & 1U)) {
                if (GetParentMenu() == 7) {
                    g_scenarioEventContext->flags &= ~ScenarioForceActivation;
                    record->flags |= ScenarioTalkPromptClockStarted;
                    record->flags |= ScenarioTalkAllowUnforcedActivation;
                    EndScenarioTalkSession(record);
                }
            }
            if ((record->flags >> ScenarioTalkAllowUnforcedActivationBit) & 1U)
                return;
            const LegacyInputSlot *const input = ctrlGetPadInputBuffer0(GetMapPadControlEntry());
            if (input && !(input->pressedPriority & 0x200U) && !(input->held & 0xf0c0U) &&
                *reinterpret_cast<const std::uint16_t *>(&input->leftStickX) == 0x8080U)
                return;
            if (GetParentMenu() == 7) {
                EndScenarioTalkSession(record);
                record->flags |= ScenarioTalkAllowUnforcedActivation;
            }
#endif
            return;
        }
        if (btnCheck(shen_name(SHEN_NAME4('B', 'T', 'M', 'T')))) {
            if (!record->localState.defaultRoot) {
                ExecuteAicaCommand(0x800abU, 0, 0);
                return;
            }
            record->localState.requestedRoot = 1;
        }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        record->flags &= ~(ScenarioTalkActivationBlocked | ScenarioTalkCompletedResume);
        if (UpdateSelectorMemo())
            return;
        if (!IsPlayerControlEnabled() && ((g_scenarioEventContext->flags >> ScenarioForceInteractionBit) & 1U) == 0)
            return;
#else
        record->flags &= ~(ScenarioTalkResumeAfterSection | ScenarioTalkRestartSection);
#endif
        BeginScenarioTalkSession(record);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (record->localState.requestedRoot == 1) {
            if (record->localState.alternateRoot) {
                record->runtime.cursor = record->localState.alternateRoot;
                record->localState.requestedRoot = 3;
            } else {
                record->runtime.cursor = record->localState.defaultRoot;
                record->localState.requestedRoot = 2;
            }
            record->state->flags |= 8U;
            record->flags &= ~ScenarioTalkSavedScript;
            record->runtime.savedCursor = 0;
            record->runtime.pendingCursor = 0;
        } else {
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if ((record->state->flags & 4U) || static_cast<std::int32_t>(record->localState.retainedRootState) < 0) {
            const std::byte *entry = record->script + record->state->resumeOffsets[1];
#else
        if (record->state->flags & 4U) {
            const std::byte *entry = record->script + record->state->resumeOffsets[1];
            if (record->localState.requestedRoot)
                entry = record->script + record->state->resumeOffsets[3];
#endif
            std::uint32_t offset = *entry++;
            offset = (offset << 8) + *entry++;
            offset = (offset << 8) + *entry++;
            if (offset & 0x800000U)
                offset |= 0xff000000U;
            if (offset) {
                record->flags |= ScenarioTalkSavedScript;
                record->runtime.savedCursor = entry;
                record->runtime.cursor = entry + static_cast<std::int32_t>(offset);
            } else {
                record->runtime.savedCursor = 0;
                record->runtime.cursor = entry;
            }
            record->state->flags &= 0xfffbU;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (static_cast<std::int32_t>(record->localState.retainedRootState) < 0)
                record->localState.retainedRootState = 1;
#endif
        } else
            record->runtime.cursor += 3;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        switch (record->localState.requestedRoot) {
        case 1:
            if (record->localState.alternateRoot) {
                record->runtime.cursor = record->localState.alternateRoot;
                record->localState.requestedRoot = 3;
            } else {
                record->runtime.cursor = record->localState.defaultRoot;
                record->localState.requestedRoot = 2;
            }
            if (!record->localState.retainedRootState)
                record->localState.retainedRootState = 0xffffffffU;
            record->flags &= ~ScenarioTalkSavedScript;
            record->runtime.savedCursor = 0;
            record->runtime.pendingCursor = 0;
            break;
        case 2:
            record->localState.requestedRoot = 5;
            break;
        }
#else
            if (record->localState.requestedRoot == 2)
                record->localState.requestedRoot = 5;
        }
#endif
    }
    scenarioLineTimeOffset = 0.0f;
    scenarioLineHoldFrames = 0;
    reinterpret_cast<ScenarioEventContextStorage *>(g_scenarioEventContext)->randomSelectionCount = 0;
    scenStepRecordProgram(record);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static const std::byte *scenSelectRecordStart(ScenarioFreeTalkCharacter *record) {
    const std::byte *cursor;
    if (((record->flags >> 1) & 1) || record->executionState == 6 || (!kScenarioTalkGameJam && record->localState.requestedRoot))
        cursor = record->runtime.cursor;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    else if (((g_scenarioEventContext->flags >> 6) & 1) && record->state->resumeOffsets[0]) {
        g_scenarioEventContext->flags &= ~0x40U;
        cursor = record->script + record->state->resumeOffsets[0];
    }
#endif
    else if (!record->executionState) {
        if ((g_scenarioEventContext->flags & 1U) && record->requestedSection != -1)
            cursor = FindScenarioIndexedSection(record, record->requestedSection);
        else
            cursor = record->script;
    } else if (record->executionState > 3)
        cursor = record->runtime.cursor;
    else if (record->executionState == 1) {
        if (record->state->resumeOffsets[2] > record->state->resumeOffsets[kScenarioTalkGameJam ? 3 : 0])
            cursor = record->script + record->state->resumeOffsets[2] - 2;
        else if (record->state->resumeOffsets[1] > record->state->resumeOffsets[kScenarioTalkGameJam ? 3 : 0])
            cursor = record->script + record->state->resumeOffsets[1] - 1;
        else
            cursor = record->script + record->state->resumeOffsets[kScenarioTalkGameJam ? 3 : 0];
    } else
        cursor = record->script;
    if (static_cast<std::uint16_t>(record->dialogueFlagId) != 0xffff && (record->flags & 0x3cU)) {
        if ((record->flags >> 3) & 1) {
            if (record->localState.requestedRoot == 4)
                cursor = record->localState.alternateRoot + 11;
            ResolveScenarioChoiceSlot(record);
            cursor += static_cast<std::uint16_t>(record->dialogueFlagId) * 2;
        }
        if ((record->flags >> 4) & 1) {
            ResolveScenarioChoiceSlot(record);
            cursor = scenarioChoiceTargets[static_cast<std::uint16_t>(record->dialogueFlagId)];
            if (!cursor)
                cursor = scenarioChoiceTargets[0];
        }
        if ((record->flags >> 2) & 1) {
            if (record->localState.requestedRoot == 4)
                cursor = record->localState.alternateRoot + 2;
            if (record->dialogueFlagId)
                record->dialogueFlagId = 1;
            cursor += static_cast<std::uint16_t>(record->dialogueFlagId) * 2;
        }
        if (((record->flags >> 5) & 1) && record->dialogueFlagId)
            cursor += 2;
        if ((record->flags & 0x18U) && ((record->flags >> (kScenarioTalkGameJam ? ScenarioTalkResumeAfterSectionBit : ScenarioTalkMoneyIconOpenBit)) & 1)) {
            CloseMoneyIcon();
            record->flags &= ~(kScenarioTalkGameJam ? ScenarioTalkResumeAfterSection : ScenarioTalkMoneyIconOpen);
        }
        record->flags &= ~8U;
        record->flags &= ~0x10U;
        record->flags &= ~4U;
        record->flags &= ~0x20U;
        if (record->localState.requestedRoot == 4)
            record->localState.requestedRoot = 5;
        record->flags &= ~(kScenarioTalkGameJam ? (ScenarioTalkActivationBlocked | ScenarioTalkCompletedResume) : (ScenarioTalkResumeAfterSection | ScenarioTalkRestartSection));
    }
    return cursor;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static const std::byte *scenExecuteLineOpcode(ScenarioFreeTalkCharacter *record, const std::byte *cursor, std::int32_t *stop) {
    const std::uint8_t opcode = *cursor++;
    std::uint32_t value = (opcode & 15) << 8;
    std::int32_t index;
    value += *cursor++;
    switch (opcode & 0xf0) {
    case 0x10:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (record->flags & (ScenarioTalkInterrupted | ScenarioTalkSavedScript))
            break;
        if (!record->runtime.returnCursor) {
            if (cursor == record->state->resumeOffsets[0] + record->script) {
                if (record->state->resumeOffsets[3])
                    cursor = record->state->resumeOffsets[3] + record->script;
                if (cursor < record->state->resumeOffsets[2] + record->script)
                    cursor = record->state->resumeOffsets[2] + record->script - 2;
                if (cursor < record->state->resumeOffsets[1] + record->script) {
                    cursor = record->state->resumeOffsets[1] + record->script;
                    record->executionState = 5;
                    *stop = 1;
                    break;
                }
            } else {
                record->state->resumeOffsets[3] = reinterpret_cast<std::uintptr_t>(cursor) - reinterpret_cast<std::uintptr_t>(record->script);
                record->state->resumeOffsets[2] = 0;
                record->flags &= ~ScenarioTalkResumeReached;
            }
        }
        record->state->resumeOffsets[1] = 0;
        break;
#else
        if (record->state->resumeOffsets[0])
            break;
        if (record->flags & (ScenarioTalkInterrupted | ScenarioTalkSavedScript))
            break;
        if (record->localState.requestedRoot)
            break;
        record->state->resumeOffsets[0] = reinterpret_cast<std::uintptr_t>(cursor) - reinterpret_cast<std::uintptr_t>(record->script);
        break;
#endif
    case 0x30: {
        index = 0;
        while ((cursor[index] & 0xf0) == 0x30)
            index += 2;
        if ((cursor[index] & 0xf0) != 0x20 && (cursor[index] != 0xe0 || (*(cursor + index + 4) & 0xf0) != 0x20)) {
            QueueScenarioRecordAction(record, value);
            while ((*cursor & 0xf0) == 0x30) {
                value = (*cursor++ & 15) << 8;
                QueueScenarioRecordAction(record, value + *cursor++);
            }
            record->flags |= ScenarioTalkWaitAction;
            record->runtime.actionFrames = 0;
            g_scenarioEventContext->flags &= ~0x10U;
            record->executionState = 7;
            *stop = 1;
            break;
        }
    }
    case 0x20:
        record->dialogue.firstLine = 0;
        cursor = scenBuildDialogueCues(record, cursor - 2);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        for (index = 1; index < g_freeTalkVisibleCharacterCount; ++index) {
            if (record->name == g_freeTalkVisibleCharacters[index]) {
                RecordScenarioTalkOccurrence(record->savedStateIndex);
            } else {
                ScenarioFreeTalkCharacter *const participant = FindScenarioFreeTalkCharacter(g_freeTalkVisibleCharacters[index]);
                if (participant)
                    RecordScenarioTalkOccurrence(participant->savedStateIndex);
            }
        }
#endif
        record->flags |= (ScenarioTalkLineBlock | ScenarioTalkPresentationActive);
        record->flags |= ScenarioTalkNextCue;
        record->executionState = 4;
        record->dialogue.dialoguePreparation = 0;
        g_scenarioEventContext->flags &= ~ScenarioLinePrepared;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        g_scenarioEventContext->pendingFaceCharacter = 0;
#endif
        scenarioLineHoldFrames = 15;
        *stop = 1;
        break;
    case 0x40:
        if (g_scntExpressionResult)
            break;
        if (value & 0x800U)
            value |= 0xfffff000U;
        cursor += value;
        break;
    case 0x50:
        if (value & 0x800U)
            value |= 0xfffff000U;
        cursor += value;
        if (VisitScntBranch(cursor))
            *stop = 1;
        break;
    case 0x60:
        ClearOrSetShenmueFlags(value, 1);
        break;
    case 0x70:
        ClearOrSetShenmueFlags(value, 0);
        break;
    case 0x00:
    default:
        break;
    }
    return cursor;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static const std::byte *scenExecuteStreamOpcode(ScenarioFreeTalkCharacter *record, const std::byte *cursor, std::int32_t *stop) {
    std::uint8_t opcode;
    std::int32_t low, operand;
    opcode = *cursor++;
    low = opcode & 15;
    switch (opcode & 0xf0) {
    case 0x80:
        operand = *cursor++ << 8;
        operand += *cursor++;
        operand += low << 16;
        if (operand & 0x80000)
            operand |= 0xfff00000;
        record->runtime.returnCursor = cursor;
        cursor += operand;
        break;
    case 0x90:
        ++cursor;
        if (!(record->flags & (ScenarioTalkInterrupted | ScenarioTalkSavedScript)) && !record->localState.requestedRoot) {
            record->flags |= ScenarioTalkResumeReached;
            record->state->resumeOffsets[2] =
                static_cast<std::uint16_t>(reinterpret_cast<std::int32_t>(cursor) - reinterpret_cast<std::int32_t>(record->script));
            record->runtime.pendingCursor = 0;
        }
        break;
    case 0xa0:
        operand = *cursor++;
        ApplyScenarioFaceLook((opcode << 16) | (operand << 8) | *cursor++);
        break;
    case 0xb0:
        switch (opcode & 15) {
        case 0:
            g_scenarioSubtitleHoldFrames = -1;
            if (RequestScenarioNpcSceneRoute(record->name, (cursor[3] << 24) | (cursor[2] << 16) | (cursor[1] << 8) | cursor[0])) {
                ResumeNpcRouteAfterSceneChange(record->name);
                SetScenarioFollowCharacter(record->name);
            }
            cursor += 4;
            break;
        case 1:
            record->commandState = *cursor++;
            break;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        case 2:
            record->state->flags |= 0x20U;
            break;
#endif
        }
        break;
    case 0xc0:
        switch (opcode & 15) {
        case 1:
            ScenarioSpeakerLetter() = *cursor++;
            break;
        case 2:
            ScenarioListenerLetter() = *cursor++;
            break;
        case 3:
            reinterpret_cast<std::uint8_t *>(&record->retained08)[0] = *cursor++;
            break;
        case 4:
            reinterpret_cast<std::uint8_t *>(&record->retained08)[1] = *cursor++;
            break;
        case 5:
            reinterpret_cast<std::uint8_t *>(&record->retained08)[2] = *cursor++;
            break;
        case 6:
            reinterpret_cast<std::uint8_t *>(&record->retained08)[3] = *cursor++;
            break;
        case 7:
            record->selection = static_cast<std::int8_t>(*cursor++);
            break;
        default:
            ++cursor;
            break;
        }
        break;
    case 0xd0:
        operand = *cursor++ << 8;
        operand += *cursor++;
        operand += low << 16;
        if (operand & 0x80000)
            operand |= 0xfff00000;
        cursor += operand;
        if (VisitScntBranch(cursor))
            *stop = 1;
        break;
    }
    return cursor;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static bool SettleScenarioPromptFacing(ScenarioFreeTalkCharacter *record) {
    bool requested = false;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    {
#else
    if (!record->localState.requestedRoot) {
#endif
        if (!g_scenarioSuppressPlayerFacing && !g_scenarioPlayerFacingIssued) {
            QueueScenarioRecordAction(record, 140);
            requested = true;
        }
        if (!g_scenarioSuppressNpcFacing && !g_scenarioNpcFacingIssued) {
            QueueScenarioRecordAction(record, 40);
            requested = true;
        }
        if (g_scenarioFaceForwardMode) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            QueueScenarioRecordAction(record, 16);
#else
            QueueScenarioRecordAction(record, -16);
#endif
            requested = true;
        }
        if (requested) {
            record->flags |= ScenarioTalkWaitAction;
            record->runtime.actionFrames = 0;
            g_scenarioEventContext->flags &= ~0x10U;
            record->executionState = 7;
        }
    }
    return requested;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const std::byte *scenExecuteChoiceOpcode(ScenarioFreeTalkCharacter *record, const std::byte *cursor, std::int32_t *stop) {
    std::int16_t choices[4];
    std::int32_t i, j, k, n;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    bool authorControl;
#endif
    const std::int8_t opcode = *cursor++;
    n = *cursor++;
    switch (static_cast<std::uint8_t>(opcode)) {
    case 0xe0:
        i = static_cast<std::int32_t>(static_cast<float>(n) * dc::sdk::RandomFloat());
        if (SCENARIO_EVENT_STORAGE->randomSelectionCount < 3 &&
            SCENARIO_EVENT_STORAGE->randomSelections[SCENARIO_EVENT_STORAGE->randomSelectionCount] == static_cast<std::uint32_t>(i)) {
            if (!i)
                i = n;
            --i;
        }
        if (SCENARIO_EVENT_STORAGE->randomSelectionCount < 3) {
            SCENARIO_EVENT_STORAGE->randomSelections[SCENARIO_EVENT_STORAGE->randomSelectionCount] = i;
            ++SCENARIO_EVENT_STORAGE->randomSelectionCount;
        }
        for (; i != 0; --i) {
            n = ((cursor[0] & 15) << 8) | cursor[1];
            cursor += n + 2;
        }
        break;
    case 0xe1:
        if (record->localState.requestedRoot == 4) {
            record->executionState = 6;
            *stop = 1;
            cursor -= 2;
            break;
        }
        if (SettleScenarioPromptFacing(record)) {
            *stop = 1;
            cursor -= 2;
            break;
        }
        ++cursor;
        record->promptTimeout = 10800;
        for (i = 0; i < 4; ++i) {
            scenarioChoiceIds[i] = (cursor[0] << 8) | cursor[1];
            cursor += 2;
        }
        choices[0] = scenarioChoiceIds[0];
        choices[1] = scenarioChoiceIds[1];
        choices[2] = scenarioChoiceIds[2];
        choices[3] = scenarioChoiceIds[3];
        SetupControlSpeakAndUI_Internal(choices, static_cast<std::int16_t>(record->promptTimeout) ? static_cast<std::int16_t>(record->promptTimeout) : 0x7fff,
            0xffff, static_cast<std::int16_t>(record->promptTimeout) ? 2 : 0, record->localState.requestedRoot ? 3 : 1);
        if (record->localState.requestedRoot ||
            ((record->flags >> (kScenarioTalkGameJam ? ScenarioTalkResumeAfterSectionBit : ScenarioTalkMoneyIconOpenBit)) & 1)) {
            SetPlayerCashOrMoney(0, 1);
            KeepMoneyIconOpen();
            record->flags |= kScenarioTalkGameJam ? ScenarioTalkResumeAfterSection : ScenarioTalkMoneyIconOpen;
        }
        record->flags |= (ScenarioTalkChoicePrompt | ScenarioTalkChoicePending);
        record->executionState = 6;
        *stop = 1;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (SCENARIO_AUTHOR_CONTROL_ACTIVE)
#else
        authorControl = SCENARIO_AUTHOR_CONTROL_ACTIVE;
        if (authorControl)
#endif
            ResumeConversationCameraWrapper();
        if (record->localState.requestedRoot == 2)
            record->localState.requestedRoot = 5;
        if (record->localState.requestedRoot == 3) {
            cursor = record->localState.defaultRoot;
            record->localState.requestedRoot = 4;
        }
        break;
    case 0xe2:
        if (record->localState.requestedRoot == 4) {
            record->executionState = 6;
            *stop = 1;
            cursor -= 2;
            break;
        }
        if (SettleScenarioPromptFacing(record)) {
            *stop = 1;
            cursor -= 2;
            break;
        }
        choices[0] = -1;
        choices[1] = 0;
        choices[2] = 1;
        choices[3] = -1;
        SetupControlSpeakAndUI_Internal(choices, 0x7fff, 0xffff, 3, 1);
        record->flags |= (ScenarioTalkBinaryPrompt | ScenarioTalkChoicePending);
        record->executionState = 6;
        *stop = 1;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (SCENARIO_AUTHOR_CONTROL_ACTIVE)
#else
        authorControl = SCENARIO_AUTHOR_CONTROL_ACTIVE;
        if (authorControl)
#endif
            ResumeConversationCameraWrapper();
        if (record->localState.requestedRoot == 2)
            record->localState.requestedRoot = 5;
        if (record->localState.requestedRoot == 3) {
            cursor = record->localState.defaultRoot;
            record->localState.requestedRoot = 4;
        }
        break;
    case 0xe3:
        break;
    case 0xe5: {
        if (record->localState.requestedRoot == 4) {
            record->executionState = 6;
            *stop = 1;
            cursor -= 2;
            break;
        }
        if (SettleScenarioPromptFacing(record)) {
            *stop = 1;
            cursor -= 2;
            break;
        }
        record->promptTimeout = 10800;
        for (i = 0; i < 100; ++i)
            scenarioLinkedChoices[i].target = 0;
        for (i = 0; i < 5; ++i) {
            scenarioChoiceIds[i] = 0xffff;
            scenarioChoiceRanks[i] = -1;
            scenarioChoiceGroups[i] = 0;
        }
        for (i = 0; i < 6; ++i)
            scenarioChoiceTargets[i] = 0;
        const std::byte *entry = cursor;
        while (i = *entry++, i = i << 8 | *entry++, !(i & 0x8000)) {
            const std::int32_t high = (*entry++ & 15) << 8;
            n = high | *entry++;
            if (n & 0x800)
                n |= ~0xfff;
            const std::byte *data = entry;
            entry += n;
            if (i) {
                const std::int32_t rank = static_cast<std::int8_t>(*data++);
                if (rank < 0) {
                    scenarioChoiceIds[0] = i;
                    scenarioChoiceRanks[0] = -1;
                    scenarioChoiceGroups[0] = 0;
                    scenarioChoiceTargets[1] = data;
                } else {
                    n = *data++;
                    const std::int32_t priority = static_cast<std::int8_t>(*data++);
                    if (*data++ == 0xf0) {
                        data = DecodeScntExpression(data, record);
                        if (g_scntExpressionResult && (!scenarioLinkedChoices[n].target || scenarioLinkedChoices[n].priority < priority)) {
                            scenarioLinkedChoices[n].id = i;
                            scenarioLinkedChoices[n].rank = rank;
                            scenarioLinkedChoices[n].priority = priority;
                            scenarioLinkedChoices[n].target = data;
                        }
                    }
                }
            } else
                scenarioChoiceTargets[0] = data;
        }
        if (!scenarioChoiceTargets[0])
            scenarioChoiceTargets[0] = entry;
        for (i = 0; i < 100; ++i) {
            if (!scenarioLinkedChoices[i].target)
                continue;
            for (j = 0; j < 4; ++j) {
                if (scenarioChoiceRanks[j] < scenarioLinkedChoices[i].rank) {
                    for (k = 3; k > j; --k) {
                        scenarioChoiceIds[k] = scenarioChoiceIds[k - 1];
                        scenarioChoiceRanks[k] = scenarioChoiceRanks[k - 1];
                        scenarioChoiceGroups[k] = scenarioChoiceGroups[k - 1];
                        scenarioChoiceTargets[k + 1] = scenarioChoiceTargets[k];
                    }
                    scenarioChoiceIds[j] = scenarioLinkedChoices[i].id;
                    scenarioChoiceRanks[j] = scenarioLinkedChoices[i].rank;
                    scenarioChoiceGroups[j] = i;
                    scenarioChoiceTargets[j + 1] = scenarioLinkedChoices[i].target;
                    break;
                }
            }
        }
        if (scenarioChoiceIds[1] != 0xffff && scenarioChoiceIds[2] == 0xffff) {
            scenarioChoiceIds[2] = scenarioChoiceIds[1];
            scenarioChoiceRanks[2] = scenarioChoiceRanks[1];
            scenarioChoiceGroups[2] = scenarioChoiceGroups[1];
            scenarioChoiceTargets[3] = scenarioChoiceTargets[2];
            scenarioChoiceIds[1] = scenarioChoiceIds[0];
            scenarioChoiceRanks[1] = scenarioChoiceRanks[0];
            scenarioChoiceGroups[1] = scenarioChoiceGroups[0];
            scenarioChoiceTargets[2] = scenarioChoiceTargets[1];
            scenarioChoiceIds[0] = scenarioChoiceIds[3];
            scenarioChoiceRanks[0] = scenarioChoiceRanks[3];
            scenarioChoiceGroups[0] = scenarioChoiceGroups[3];
            scenarioChoiceTargets[1] = scenarioChoiceTargets[4];
        }
        j = 0;
        for (i = 0, k = -1; i < 4; ++i)
            if (scenarioChoiceIds[i] != 0xffff) {
                if (scenarioChoiceGroups[i] == 98)
                    k = i;
                ++j;
            }
        if (k >= 0) {
            scenarioChoiceIds[4] = scenarioChoiceIds[k];
            scenarioChoiceRanks[4] = scenarioChoiceRanks[k];
            scenarioChoiceGroups[4] = scenarioChoiceGroups[k];
            scenarioChoiceTargets[5] = scenarioChoiceTargets[k + 1];
            for (i = k; i > 0; --i) {
                scenarioChoiceIds[i] = scenarioChoiceIds[i - 1];
                scenarioChoiceRanks[i] = scenarioChoiceRanks[i - 1];
                scenarioChoiceGroups[i] = scenarioChoiceGroups[i - 1];
                scenarioChoiceTargets[i + 1] = scenarioChoiceTargets[i];
            }
            scenarioChoiceIds[i] = 0xffff;
            scenarioChoiceRanks[i] = -1;
            scenarioChoiceGroups[i] = 0;
            scenarioChoiceTargets[i + 1] = 0;
            j = j == 2;
            scenarioChoiceIds[j] = scenarioChoiceIds[4];
            scenarioChoiceRanks[j] = scenarioChoiceRanks[4];
            scenarioChoiceGroups[j] = scenarioChoiceGroups[4];
            scenarioChoiceTargets[j + 1] = scenarioChoiceTargets[5];
        }
        j = 0;
        for (i = 0, k = -1; i < 4; ++i)
            if (scenarioChoiceIds[i] != 0xffff) {
                if (scenarioChoiceGroups[i] == 99)
                    k = i;
                ++j;
            }
        if (k >= 0) {
            scenarioChoiceIds[4] = scenarioChoiceIds[k];
            scenarioChoiceRanks[4] = scenarioChoiceRanks[k];
            scenarioChoiceGroups[4] = scenarioChoiceGroups[k];
            scenarioChoiceTargets[5] = scenarioChoiceTargets[k + 1];
            for (i = k; i < 3; ++i) {
                scenarioChoiceIds[i] = scenarioChoiceIds[i + 1];
                scenarioChoiceRanks[i] = scenarioChoiceRanks[i + 1];
                scenarioChoiceGroups[i] = scenarioChoiceGroups[i + 1];
                scenarioChoiceTargets[i + 1] = scenarioChoiceTargets[i + 2];
            }
            if (j == 3)
                for (i = 3; i > 0; --i) {
                    scenarioChoiceIds[i] = scenarioChoiceIds[i - 1];
                    scenarioChoiceRanks[i] = scenarioChoiceRanks[i - 1];
                    scenarioChoiceGroups[i] = scenarioChoiceGroups[i - 1];
                    scenarioChoiceTargets[i + 1] = scenarioChoiceTargets[i];
                }
            scenarioChoiceIds[i] = 0xffff;
            scenarioChoiceRanks[i] = -1;
            scenarioChoiceGroups[i] = 0;
            scenarioChoiceTargets[i + 1] = 0;
            if (j > 3)
                j = 3;
            else if (j < 2)
                j = 0;
            scenarioChoiceIds[j] = scenarioChoiceIds[4];
            scenarioChoiceRanks[j] = scenarioChoiceRanks[4];
            scenarioChoiceGroups[j] = scenarioChoiceGroups[4];
            scenarioChoiceTargets[j + 1] = scenarioChoiceTargets[5];
        }
        choices[0] = scenarioChoiceIds[0];
        choices[1] = scenarioChoiceIds[1];
        choices[2] = scenarioChoiceIds[2];
        choices[3] = scenarioChoiceIds[3];
        SetupControlSpeakAndUI_Internal(choices, static_cast<std::int16_t>(record->promptTimeout) ? static_cast<std::int16_t>(record->promptTimeout) : 0x7fff,
            0xffff, static_cast<std::int16_t>(record->promptTimeout) ? 2 : 0, record->localState.requestedRoot ? 3 : 1);
        if (record->localState.requestedRoot ||
            ((record->flags >> (kScenarioTalkGameJam ? ScenarioTalkResumeAfterSectionBit : ScenarioTalkMoneyIconOpenBit)) & 1)) {
            SetPlayerCashOrMoney(0, 1);
            KeepMoneyIconOpen();
            record->flags |= kScenarioTalkGameJam ? ScenarioTalkResumeAfterSection : ScenarioTalkMoneyIconOpen;
        }
        record->flags |= (ScenarioTalkLinkedPrompt | ScenarioTalkChoicePending);
        record->executionState = 6;
        *stop = 1;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (SCENARIO_AUTHOR_CONTROL_ACTIVE)
#else
        authorControl = SCENARIO_AUTHOR_CONTROL_ACTIVE;
        if (authorControl)
#endif
            ResumeConversationCameraWrapper();
        if (record->localState.requestedRoot == 2)
            record->localState.requestedRoot = 5;
        if (record->localState.requestedRoot == 3) {
            cursor = record->localState.defaultRoot;
            record->localState.requestedRoot = 4;
        }
        break;
    }
    case 0xe6:
        --cursor;
        if (record->localState.requestedRoot == 4)
            break;
        record->flags |= 0x20U;
        record->executionState = 6;
        scenarioPromptFrames = 0;
        CaptureScenarioTalkInput();
        *stop = 1;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (SCENARIO_AUTHOR_CONTROL_ACTIVE)
#else
        authorControl = SCENARIO_AUTHOR_CONTROL_ACTIVE;
        if (authorControl)
#endif
            ResumeConversationCameraWrapper();
        if (record->localState.requestedRoot == 2)
            record->localState.requestedRoot = 5;
        break;
    default:
        cursor += n;
    }
    return cursor;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
const std::byte *scenExecuteControlOpcode(ScenarioFreeTalkCharacter *record, const std::byte *cursor, std::int32_t *stop) {
    const std::uint32_t opcode = *cursor++;
    switch (opcode) {
    case 0xf0:
        cursor = DecodeScntExpression(cursor, record);
        break;
    case 0xf2:

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if ((cursor[3] & 0xf0U) == 0x90U) {
            cursor += 3;
            break;
        }
        if (!(record->flags & (ScenarioTalkInterrupted | ScenarioTalkSavedScript)) && !record->localState.requestedRoot)
            record->state->resumeOffsets[1] = reinterpret_cast<std::uint32_t>(cursor) - reinterpret_cast<std::uint32_t>(record->script);
        if (record->localState.requestedRoot == 4)
            record->state->resumeOffsets[1] = reinterpret_cast<std::uint32_t>(cursor) - reinterpret_cast<std::uint32_t>(record->script);
        record->executionState = 5;
        *stop = 1;
        break;
#else
        if ((cursor[3] & 0xf0U) == 0x90U) {
            cursor += 3;
            break;
        }
        if (!(record->flags & (ScenarioTalkInterrupted | ScenarioTalkSavedScript)) && !record->localState.requestedRoot)
            record->state->resumeOffsets[1] = reinterpret_cast<std::uintptr_t>(cursor) - reinterpret_cast<std::uintptr_t>(record->script);
        record->state->resumeOffsets[3] = reinterpret_cast<std::uintptr_t>(cursor) - reinterpret_cast<std::uintptr_t>(record->script);
        record->executionState = 5;
        *stop = 1;
        break;
#endif
    case 0xf3:
    case 0xfa:

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (CanActivateScenarioCandidate() && !(record->state->flags & 2U) &&
            (((g_scenarioEventContext->flags >> ScenarioForceInteractionBit) & 1U) || opcode != 0xf3 ||
                (!EV_GetShenmueFlag(401) && !plymIsInterpolationActive() && ((record->flags >> ScenarioTalkPlayerUnavailableBit) & 1U))))
            goto activate;
        record->flags |= ScenarioTalkAlreadyActivated;
        record->executionState = 3;
        *stop = 1;
        cursor--;
        break;
#else
        if (((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) == 0) {
            if (!CanActivateScenarioCandidate())
                record->nativeFlags.activationFailures |= 1U;
            if (record->state->flags & 2U)
                record->nativeFlags.activationFailures |= 2U;
            if (!AreScenarioParticipantsPresent(record))
                record->nativeFlags.activationFailures |= 4U;
            if (((g_scenarioEventContext->flags >> ScenarioForceInteractionBit) & 1U) == 0 && opcode == 0xf3 &&
                (EV_GetShenmueFlag(401) || plymIsInterpolationActive() || ((record->flags >> ScenarioTalkAllowUnforcedActivationBit) & 1U) == 0))
                record->nativeFlags.activationFailures |= 8U;
            if ((record->flags >> 22) & 15U) {
                record->executionState = 3;
                *stop = 1;
                --cursor;
                break;
            }
        }
        goto activate;
#endif
    activate:
        BeginScenarioTalkSession(record);
        record->flags |= ScenarioTalkSuppressCamera;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (record->name != CHARACTER_SHENHUA)
#else
        record->state->flags &= ~4U;
        if (record->name != SCENARIO_INTERNAL_CHARACTER)
#endif
            record->state->flags |= 2U;
        SetScenarioTalkActivationCount(record, GetScenarioTalkActivationCount(record) + 1);
        break;
    case 0xf5: {
        std::int32_t offset = *cursor++;
        offset <<= 8;
        offset += *cursor++;
        offset <<= 8;
        offset += *cursor++;
        if (offset & 0x800000)
            offset |= 0xff000000;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        record->runtime.pendingCursor = cursor + offset;
#endif
        break;
    }
    case 0xf6: {

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        std::int32_t complete = 1;
        if (((record->flags >> ScenarioTalkCharacterActiveBit) & 1U) == 0) {
            record->flags |= ScenarioTalkCharacterActive;
            complete = 0;
            record->flags &= ~(ScenarioTalkActivationBlocked | ScenarioTalkCompletedResume);
            record->flags |= ScenarioTalkCompletedResume;
        }
        if (record->state->resumeOffsets[2] > record->state->resumeOffsets[1]) {
            complete = 0;
            record->flags &= ~(ScenarioTalkActivationBlocked | ScenarioTalkCompletedResume);
            record->flags |= ScenarioTalkActivationBlocked;
        }
        if (record->state->resumeOffsets[2] <= record->state->resumeOffsets[3]) {
            complete = 0;
            record->flags |= (ScenarioTalkActivationBlocked | ScenarioTalkCompletedResume);
        }
        if (complete) {
            QueueScenarioRecordAction(record, -3);
            record->executionState = 1;
            record->flags |= ScenarioTalkResumeReached;
            SetScenarioTalkCompletedCount(record, GetScenarioTalkCompletedCount(record) + 1);
        } else {
            QueueScenarioRecordAction(record, -5);
            record->executionState = 3;
            cursor = record->script;
            record->runtime.cursor = cursor;
            record->state->resumeOffsets[2] = 0;
            record->state->resumeOffsets[1] = 0;
            record->flags &= ~ScenarioTalkResumeReached;
        }
        record->flags &= ~ScenarioTalkParticipantsAbsent;
        record->flags &= ~ScenarioTalkAllowVoiceOverlap;
        *stop = 1;
        break;
    }
#else
        std::int32_t complete = 1;
        if (!record->localState.requestedRoot) {
            if (((record->flags >> ScenarioTalkCharacterActiveBit) & 1U) == 0) {
                complete = 0;
                record->flags |= ScenarioTalkCharacterActive;
                record->flags &= ~(ScenarioTalkResumeAfterSection | ScenarioTalkRestartSection);
                record->flags |= ScenarioTalkRestartSection;
            }
            if (record->state->resumeOffsets[2] > record->state->resumeOffsets[1]) {
                complete = 0;
                record->flags &= ~(ScenarioTalkResumeAfterSection | ScenarioTalkRestartSection);
                record->flags |= ScenarioTalkResumeAfterSection;
            }
            if (record->state->resumeOffsets[2] <= record->state->resumeOffsets[0]) {
                complete = 0;
                record->flags |= ScenarioTalkResumeAfterSection | ScenarioTalkRestartSection;
            }
            if (complete) {
                QueueScenarioRecordAction(record, -3);
                record->executionState = 1;
                record->flags |= ScenarioTalkResumeReached;
                SetScenarioTalkCompletedCount(record, GetScenarioTalkCompletedCount(record) + 1);
            } else {
                QueueScenarioRecordAction(record, -5);
                record->executionState = 3;
                cursor = record->script;
                record->runtime.cursor = cursor;
                record->state->resumeOffsets[2] = 0;
                record->state->resumeOffsets[1] = 0;
                record->flags &= ~ScenarioTalkResumeReached;
            }
            record->flags &= ~ScenarioTalkCompletedResume;
        } else {
            record->flags |= ScenarioTalkCharacterActive;
            QueueScenarioRecordAction(record, -3);
            record->executionState = 1;
        }
        record->flags &= ~ScenarioTalkAllowVoiceOverlap;
        *stop = 1;
        break;
    }
#endif
    case 0xf7:
        QueueScenarioRecordAction(record, -4);
        record->executionState = 2;
        record->flags &= ~ScenarioTalkAllowVoiceOverlap;
        *stop = 1;
        break;
    case 0xf8:

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (record->state->resumeOffsets[2] > record->state->resumeOffsets[3] && ((record->flags >> ScenarioTalkCharacterActiveBit) & 1U) &&
            record->state->resumeOffsets[2] < record->state->resumeOffsets[1]) {
            QueueScenarioRecordAction(record, -3);
            record->executionState = 1;
            record->flags |= ScenarioTalkParticipantsAbsent;
            record->flags |= ScenarioTalkResumeReached;
            SetScenarioTalkCompletedCount(record, GetScenarioTalkCompletedCount(record) + 1);
        } else {
            QueueScenarioRecordAction(record, -5);
            record->executionState = 3;
            cursor = record->script;
            record->runtime.cursor = cursor;
            if (((record->flags >> ScenarioTalkCharacterActiveBit) & 1U) == 0) {
                record->flags &= ~(ScenarioTalkActivationBlocked | ScenarioTalkCompletedResume);
                record->flags |= ScenarioTalkCompletedResume;
            }
            if (record->state->resumeOffsets[2])
                record->flags |= (ScenarioTalkActivationBlocked | ScenarioTalkCompletedResume);
            record->flags |= ScenarioTalkCharacterActive;
            record->state->resumeOffsets[2] = 0;
            record->state->resumeOffsets[1] = 0;
            record->flags &= ~ScenarioTalkParticipantsAbsent;
            record->flags &= ~ScenarioTalkResumeReached;
        }
        record->flags &= ~ScenarioTalkAllowVoiceOverlap;
        *stop = 1;
        break;
#else
        if (!record->localState.requestedRoot) {
            if (record->state->resumeOffsets[2] > record->state->resumeOffsets[0] && ((record->flags >> ScenarioTalkCharacterActiveBit) & 1U) &&
                record->state->resumeOffsets[2] < record->state->resumeOffsets[1]) {
                QueueScenarioRecordAction(record, -3);
                record->executionState = 1;
                record->flags |= ScenarioTalkCompletedResume;
                record->flags |= ScenarioTalkResumeReached;
                SetScenarioTalkCompletedCount(record, GetScenarioTalkCompletedCount(record) + 1);
            } else {
                QueueScenarioRecordAction(record, -5);
                record->executionState = 3;
                cursor = record->script;
                record->runtime.cursor = cursor;
                if (((record->flags >> ScenarioTalkCharacterActiveBit) & 1U) == 0) {
                    record->flags &= ~(ScenarioTalkResumeAfterSection | ScenarioTalkRestartSection);
                    record->flags |= ScenarioTalkRestartSection;
                }
                if (record->state->resumeOffsets[2])
                    record->flags |= ScenarioTalkResumeAfterSection | ScenarioTalkRestartSection;
                record->flags |= ScenarioTalkCharacterActive;
                record->state->resumeOffsets[2] = 0;
                record->state->resumeOffsets[1] = 0;
                record->flags &= ~ScenarioTalkCompletedResume;
                record->flags &= ~ScenarioTalkResumeReached;
            }
        } else {
            record->flags |= ScenarioTalkCharacterActive;
            QueueScenarioRecordAction(record, -3);
            record->executionState = 1;
        }
        record->flags &= ~ScenarioTalkAllowVoiceOverlap;
        *stop = 1;
        break;
#endif
    case 0xf9:
        if ((record->flags >> 1) & 1U) {
            g_scenarioEventContext->flags &= ~ScenarioConversationActive;
            record->flags &= ~2U;
            cursor = record->runtime.savedCursor;
            record->runtime.savedCursor = 0;
            record->executionState = 5;
            record->flags &= ~ScenarioTalkAllowVoiceOverlap;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            record->flags &= ~ScenarioTalkPromptClockStarted;
#endif
            *stop = 1;
        } else if ((record->flags >> ScenarioTalkSavedScriptBit) & 1U) {
            record->flags &= ~ScenarioTalkSavedScript;
            cursor = record->runtime.savedCursor;
            record->runtime.savedCursor = 0;
        } else if (record->runtime.returnCursor) {
            cursor = record->runtime.returnCursor;
            record->runtime.returnCursor = 0;
        } else {
            QueueScenarioRecordAction(record, -3);
            record->executionState = 1;
            record->flags &= ~ScenarioTalkAllowVoiceOverlap;
            *stop = 1;
        }
        break;
    case 0xfc:
        g_scenarioEventContext->flags &= ~0x10U;
        record->flags |= ScenarioTalkWaitAction;
        record->runtime.actionFrames = 0;
        record->executionState = 6;
        *stop = 1;
        break;
    case 0xfd:
        record->flags |= ScenarioTalkPresentationActive;
        record->dialogue.dialoguePreparation = 0;
        g_scenarioEventContext->flags &= ~ScenarioLinePrepared;
        break;
    case 0xff:
        record->executionState = 3;
        record->flags &= ~ScenarioTalkAllowVoiceOverlap;
        *stop = 1;
        break;
    }
    return cursor;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void scenStepRecordProgram(ScenarioFreeTalkCharacter *record) {
    if (!record->name) {
        g_scenarioEventContext->activeCharacter = shen_name();
        g_scenarioEventContext->previousCharacter = 0;
        return;
    }
    const std::byte *cursor = scenSelectRecordStart(record);
    if (!cursor)
        return;
    ResetScntBranchHistory();
    std::int32_t stop = 0;
    while (!stop) {
        const std::uint8_t opcode = *cursor++;
        if (opcode < 0x80)
            cursor = scenExecuteLineOpcode(record, --cursor, &stop);
        else if (opcode < 0xe0)
            cursor = scenExecuteStreamOpcode(record, --cursor, &stop);
        else if (opcode < 0xf0)
            cursor = scenExecuteChoiceOpcode(record, --cursor, &stop);
        else
            cursor = scenExecuteControlOpcode(record, --cursor, &stop);
    }
    record->runtime.cursor = cursor;
    switch (record->executionState) {
    case 1:
    case 6:
    case 7:
    case 8:
        return;
    case 4:
        if (((record->flags >> ScenarioTalkCharacterActiveBit) & 1U) == 0) {
            record->flags |= ScenarioTalkCharacterActive;
            if (((record->flags >> 1) & 1U) == 0 && record->localState.requestedRoot != 4) {
                record->flags |= ScenarioTalkWaitStart;
                record->runtime.startFrames = 0;
                QueueScenarioRecordAction(record, -1);
                RequestScenarioCameraRestore();
                CaptureScenarioTalkInput();
            }
            reinterpret_cast<std::uint32_t *>(g_scenarioEventContext)[3] = 0;
            reinterpret_cast<std::uint32_t *>(g_scenarioEventContext)[4] = 0;
        }
        return;
    case 5:
        if ((record->flags >> ScenarioTalkCharacterActiveBit) & 1U) {
            record->flags = (record->flags & ~ScenarioTalkCharacterActive) | ScenarioTalkWaitEnd;
            record->runtime.endFrames = 0;
            QueueScenarioRecordAction(record, -2);
            ReleaseScenarioTalkInput();
        }
        return;
    default:
        if ((record->flags >> ScenarioTalkCharacterActiveBit) & 1U) {
            record->flags = (record->flags & ~ScenarioTalkCharacterActive) | ScenarioTalkWaitEnd;
            record->runtime.endFrames = 0;
            QueueScenarioRecordAction(record, -2);
            EndScenarioTalkSession(record);
        }
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void CaptureScenarioTalkInput() {
    if (
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        !(g_scenarioEventContext->flags & 0x82U)
#else
        ((g_scenarioEventContext->flags >> 1U) & 1U) == 0
#endif
        && !IsSystemScenarioRecordName(g_scenarioEventContext->activeCharacter)) {
        g_scenarioEventContext->flags |= 2U;
        g_scenarioEventContext->inputState = BindPadControlEntry(g_scenarioEventContext->padControlData);
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ReleaseScenarioTalkInput() {
    ScenarioEventContextPrefix *const context = g_scenarioEventContext;
    if ((context->flags >> 1U) & 1U) {
        context->flags &= ~2U;
        BindPadControlEntry(context->inputState);
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t IsScenarioTalkInputCaptured() {
    return (g_scenarioEventContext->flags >> 1U) & 1U;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void RequestScenarioCameraRestore() {
    g_scenarioEventContext->flags |= ScenarioRestoreCamera;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ConsumeScenarioCameraRestoreRequest() {
    if ((g_scenarioEventContext->flags >> ScenarioRestoreCameraBit) & 1U) {
        if (GetParentMenu() == 7 && !UpdateSelectorMemo() &&
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            !IsAnyItemSelectActive() &&
#endif
            !IsWristwatchOpenable())
            RestoreConversationCamera();
        g_scenarioEventContext->flags &= ~ScenarioRestoreCamera;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void BeginScenarioPlayerPresentation() {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (IsPlayerControlEnabled()) {
#else
    if (!plymIsSearchBlocked()) {
#endif
        g_scenarioEventContext->flags |= ScenarioPlayerPresentation;
        plymBeginSpecialMode();
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void EndScenarioPlayerPresentation(std::int32_t mode) {
    if ((g_scenarioEventContext->flags >> ScenarioPlayerPresentationBit) & 1U) {
        g_scenarioEventContext->flags &= ~ScenarioPlayerPresentation;
        g_scenarioPlayerFacingIssued = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        SetPlayerSpecialMode(mode);
#else
        plymEndSpecialMode(mode);
#endif
    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!mode && g_freeTalkVisibleCharacterCount) {
        Character *const character = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask))->ryo;
        if (character) {
            Vector3 zero;
            zero.x = zero.y = zero.z = 0.0f;
            SetEyeToChara(character, &zero, 16, 0);
            SelectCharacterFacialNode(character, 0);
            SetHighModelAndFaceFlagsForChara(character, 0, 10, 1.0f);
            SetFaceFlagsForChara(character, 1);
            ResetScenarioCharacterFacialClip(character);
            CharacterHandComponent *hand = AllocateHNDR(character);
            if (hand)
                SetCharacterHandRegionEnabled(hand, 0, 0, -1);
            hand = AllocateHNDL(character);
            if (hand)
                SetCharacterHandRegionEnabled(hand, 0, 0, -1);
        }
        g_freeTalkVisibleCharacterCount = 0;
    }
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ApplyScenarioFaceLook(std::uint32_t command) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    static const std::uint32_t expressions[16] = {0, 3, 1, 5, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
#else
    struct FaceLook {
        std::int16_t upper, lower;
        float upperScale, lowerScale;
    };
    typedef char FaceLookSize[sizeof(FaceLook) == 12 ? 1 : -1];
    typedef char FaceLookOffsets[offsetof(FaceLook, upper) == 0 && offsetof(FaceLook, lower) == 2 &&
        offsetof(FaceLook, upperScale) == 4 && offsetof(FaceLook, lowerScale) == 8 ? 1 : -1];
    static const FaceLook expressions[16] = {
#include "s2/scenario_face_looks.inc"
    };
#endif
    if ((g_scenarioEventContext->flags >> ScenarioConversationActiveBit) & 1U) {
        const std::int32_t participant = (static_cast<std::int32_t>(command) >> 12) & 15;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        g_scenarioParticipantFaceLooks[participant] = (command >> 8) & 15U;
#else
        const std::uint32_t expression = g_scenarioParticipantFaceLooks[participant] = (command >> 8) & 15U;
#endif
        Character *const character = ResolveScenarioTalkCharacter(g_freeTalkVisibleCharacters[participant]);
        if (character) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            SetHighModelAndFaceFlagsForChara(character, expressions[g_scenarioParticipantFaceLooks[participant]], command & 255U, 1.0f);
#else
            SetUpperFacialExpression(character, expressions[expression].upper, command & 255U,
                expressions[expression].upperScale);
            SetLowerFacialExpression(character, expressions[expression].lower, command & 255U,
                expressions[expression].lowerScale);
#endif
        }
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
struct ScenarioGameplayFlagFields {
    std::uint32_t value0 : 8, value1 : 6, value2 : 4, value3 : 2, value4 : 3, value5 : 2, value6 : 5, value7 : 2;
};
struct ScenarioGameplayFlagTable {
    ScenarioGameplayFlagFields entries[10];
};
#define SCENARIO_GAMEPLAY_FIELDS (reinterpret_cast<ScenarioGameplayFlagFields *>(g_scenarioGameplayFlags))
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static std::int32_t MapScenarioOperandKind(std::int32_t index) {
    switch (index) {
    case 6:
        return 2;
    case 5:
        return 1;
    default:
        return 0;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void UpdateGameplayFlags() {
    if (!scenarioGameplayFlagsInitialized) {
        for (std::int32_t index = 0; index < 10; ++index) {
            SCENARIO_GAMEPLAY_FIELDS[index].value0 = 1;
            SCENARIO_GAMEPLAY_FIELDS[index].value1 = 0;
            SCENARIO_GAMEPLAY_FIELDS[index].value2 = 0;
            SCENARIO_GAMEPLAY_FIELDS[index].value3 = 0;
            SCENARIO_GAMEPLAY_FIELDS[index].value4 = 0;
            SCENARIO_GAMEPLAY_FIELDS[index].value5 = 0;
            SCENARIO_GAMEPLAY_FIELDS[index].value6 = 0;
            SCENARIO_GAMEPLAY_FIELDS[index].value7 = 0;
        }
        scenarioGameplayFlagsInitialized = 1;
    }
    DateTime date;
    shenGetCurrentDateTime(date);
    if (scenarioGameplayFlagsDay != date.day) {
        for (std::int32_t index = 0; index < 10; ++index) {
            SCENARIO_GAMEPLAY_FIELDS[index].value4 = 0;
            SCENARIO_GAMEPLAY_FIELDS[index].value5 = 0;
        }
        scenarioGameplayFlagsDay = date.day;
    }
    if (scenarioGameplayFlagsStep != static_cast<std::int32_t>(GetCurrentStep())) {
        for (std::int32_t index = 0; index < 10; ++index)
            SCENARIO_GAMEPLAY_FIELDS[index].value7 = 0;
        const std::int32_t step = static_cast<std::int32_t>(GetCurrentStep());
        scenarioGameplayFlagsStep = step;
    }
}
#else
void UpdateGameplayFlags() {
    if (!g_scenarioGameplayFlags.initialized) {
        for (std::uint32_t index = 0; index < 10; ++index)
            g_scenarioGameplayFlags.words[index] = 1;
        g_scenarioGameplayFlags.initialized = 1;
    }
    DateTime date;
    shenGetCurrentDateTime(date);
    if (g_scenarioGameplayFlags.day != date.day) {
        for (std::uint32_t index = 0; index < 10; ++index)
            g_scenarioGameplayFlags.words[index] &= 0xfe0fffffU;
        g_scenarioGameplayFlags.day = date.day;
    }
    if (g_scenarioGameplayFlags.step != static_cast<std::int32_t>(GetCurrentStep())) {
        for (std::uint32_t index = 0; index < 10; ++index)
            g_scenarioGameplayFlags.words[index] &= 0x3fffffffU;
        g_scenarioGameplayFlags.step = static_cast<std::int32_t>(GetCurrentStep());
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void RestoreScenarioGameplayFlags(const ScenarioGameplayFlagState *state) {
    g_scenarioGameplayFlags[0] = state->words[0];
    g_scenarioGameplayFlags[1] = state->words[1];
    g_scenarioGameplayFlags[2] = state->words[2];
    g_scenarioGameplayFlags[3] = state->words[3];
    g_scenarioGameplayFlags[4] = state->words[4];
    g_scenarioGameplayFlags[5] = state->words[5];
    g_scenarioGameplayFlags[6] = state->words[6];
    g_scenarioGameplayFlags[7] = state->words[7];
    g_scenarioGameplayFlags[8] = state->words[8];
    g_scenarioGameplayFlags[9] = state->words[9];
    scenarioGameplayFlagsInitialized = state->initialized;
    scenarioGameplayFlagsDay = state->day;
    scenarioGameplayFlagsStep = state->step;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void SaveScenarioGameplayFlags(ScenarioGameplayFlagState *state) {
    state->words[0] = g_scenarioGameplayFlags[0];
    state->words[1] = g_scenarioGameplayFlags[1];
    state->words[2] = g_scenarioGameplayFlags[2];
    state->words[3] = g_scenarioGameplayFlags[3];
    state->words[4] = g_scenarioGameplayFlags[4];
    state->words[5] = g_scenarioGameplayFlags[5];
    state->words[6] = g_scenarioGameplayFlags[6];
    state->words[7] = g_scenarioGameplayFlags[7];
    state->words[8] = g_scenarioGameplayFlags[8];
    state->words[9] = g_scenarioGameplayFlags[9];
    state->initialized = scenarioGameplayFlagsInitialized;
    state->day = scenarioGameplayFlagsDay;
    state->step = scenarioGameplayFlagsStep;
}
#endif

// @verified - d
std::int32_t ResolveScntGameDataOperand(std::int32_t index) {
    DateTime date;
    std::int32_t result = 0;
    switch (index) {
    case 0:
        shenGetCurrentDateTime(date);
        result = date.year;
        break;
    case 1:
        shenGetCurrentDateTime(date);
        result = date.month;
        break;
    case 2:
        shenGetCurrentDateTime(date);
        result = date.day;
        break;
    case 3:
        shenGetCurrentDateTime(date);
        result = static_cast<std::int8_t>(date.week);
        break;
    case 4:
        shenGetCurrentDateTime(date);
        result = date.hour;
        break;
    case 5:
        shenGetCurrentDateTime(date);
        result = date.minute;
        break;
    case 6:
        result = GetPlayerStats(2);
        break;
    case 7:
        result = GetCurrentStep();
        break;
    case 8:
        result = GetScenarioTalkCompletedCount(FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter));
        break;
    case 9:
        result = GetScenarioTalkActivationCount(FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter));
        break;
    case 10:
        result = QueryNpcAreaSceneCheck(g_scenarioEventContext->activeCharacter, shen_name()) != 0;
        break;
    }
    return result;
}

// @verified - d
void AssignScntGameDataOperand(std::int32_t index, std::int32_t value) {
    DateTime date;
    switch (index) {
    case 0:
        shenGetCurrentDateTime(date);
        date.year = value;
        SetCurrentDateTimeTo(date);
        break;
    case 1:
        shenGetCurrentDateTime(date);
        date.month = value;
        SetCurrentDateTimeTo(date);
        break;
    case 2:
        shenGetCurrentDateTime(date);
        date.day = value;
        SetCurrentDateTimeTo(date);
        break;
    case 3:
        shenGetCurrentDateTime(date);
        date.week = value;
        SetCurrentDateTimeTo(date);
        break;
    case 4:
        shenGetCurrentDateTime(date);
        date.hour = value;
        SetCurrentDateTimeTo(date);
        break;
    case 5:
        shenGetCurrentDateTime(date);
        date.minute = value;
        SetCurrentDateTimeTo(date);
        break;
    case 6:
        SetPlayerCashOrMoney(value - GetPlayerStats(2), 1);
        break;
    case 7:
        SetSTEP(value);
        break;
    case 8:
        SetScenarioTalkCompletedCount(FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter), value);
        break;
    case 9:
        SetScenarioTalkActivationCount(FindScenarioFreeTalkCharacter(g_scenarioEventContext->activeCharacter), value);
        break;
    case 10:
        g_scenarioSubtitleHoldFrames = -1;
        SetScenarioFollowCharacter(value ? g_scenarioEventContext->activeCharacter : shen_name());
        break;
    }
}

// @verified - d
std::int32_t ResolveScenarioValue(const ScenarioValueOperand &operand) {
    switch (operand.mode) {
    case 1:
        return operand.index;
    case 6:
        return QueryNpcRouteLiveState(shen_name(operand.index));
    case 7: {
        ScenarioGameplayFlagFields *fields = SCENARIO_GAMEPLAY_FIELDS;
        return fields[MapScenarioOperandKind(operand.index)].value0;
    }
    case 8: {
        ScenarioGameplayFlagFields *fields = SCENARIO_GAMEPLAY_FIELDS;
        return fields[MapScenarioOperandKind(operand.index)].value1;
    }
    case 9: {
        ScenarioGameplayFlagFields *fields = SCENARIO_GAMEPLAY_FIELDS;
        return fields[MapScenarioOperandKind(operand.index)].value2;
    }
    case 10: {
        ScenarioGameplayFlagFields *fields = SCENARIO_GAMEPLAY_FIELDS;
        return fields[MapScenarioOperandKind(operand.index)].value3;
    }
    case 11: {
        ScenarioGameplayFlagFields *fields = SCENARIO_GAMEPLAY_FIELDS;
        return fields[MapScenarioOperandKind(operand.index)].value4;
    }
    case 12: {
        ScenarioGameplayFlagFields *fields = SCENARIO_GAMEPLAY_FIELDS;
        return fields[MapScenarioOperandKind(operand.index)].value5;
    }
    case 13: {
        ScenarioGameplayFlagFields *fields = SCENARIO_GAMEPLAY_FIELDS;
        return fields[MapScenarioOperandKind(operand.index)].value6;
    }
    case 14: {
        ScenarioGameplayFlagFields *fields = SCENARIO_GAMEPLAY_FIELDS;
        return fields[MapScenarioOperandKind(operand.index)].value7;
    }
    case 15:
        return ResolveCurrentMapOperand(operand.index);
    case 2:
        return GetInternalFlag(operand.index);
    case 3:
        return GetStoryFlag(operand.index);
    case 4:
        return GetScenarioByteStat(operand.index);
    case 5:
        return ResolveScntGameDataOperand(operand.index);
    }
    return 0;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void TickScenarioFlagNotification() {
    if (UpdateSelectorMemo()) {
        g_scenarioFlagNotificationPending = 0;
        g_scenarioFlagNotificationShown = 0;
    }
    if (!IsPlayerControlEnabled() || IsScenarioBusy() || !g_scenarioFlagNotificationPending)
        return;
    g_scenarioFlagNotificationFrames = static_cast<std::int32_t>(static_cast<std::uint32_t>(g_scenarioFlagNotificationFrames) + 1U);
    if (g_scenarioFlagNotificationFrames <= 3)
        return;
    g_scenarioFlagNotificationPending = 0;
    g_scenarioFlagNotificationShown = 1;
    void *const jingle = shenPlayAudioWithFlags(scenarioMemoJingle, 2);
    g_scenarioFlagNotificationJingle = jingle;
    RequestHelpIconItemPrompt();
}
#endif
#endif

// @verified - d
void AssignScenarioValue(const ScenarioValueOperand &operand, std::int32_t value) {
    switch (operand.mode) {
    case 7:
        if (value < 0)
            value = 0;
        if (value > 85)
            value = 85;
        {
            std::int32_t kind = MapScenarioOperandKind(operand.index);
            ScenarioGameplayFlagTable *const flags = reinterpret_cast<ScenarioGameplayFlagTable *>(g_scenarioGameplayFlags);
            flags->entries[kind].value0 = value;
        }
        break;
    case 8:
        if (value < 0)
            value = 0;
        if (value > 31)
            value = 31;
        {
            std::int32_t kind = MapScenarioOperandKind(operand.index);
            ScenarioGameplayFlagTable *const flags = reinterpret_cast<ScenarioGameplayFlagTable *>(g_scenarioGameplayFlags);
            flags->entries[kind].value1 = value;
        }
        break;
    case 9:
        if (value < 0)
            value = 0;
        if (value > 4)
            value = 4;
        {
            std::int32_t kind = MapScenarioOperandKind(operand.index);
            ScenarioGameplayFlagTable *const flags = reinterpret_cast<ScenarioGameplayFlagTable *>(g_scenarioGameplayFlags);
            flags->entries[kind].value2 = value;
        }
        break;
    case 10:
        if (value < 0)
            value = 0;
        if (value > 1)
            value = 1;
        {
            std::int32_t kind = MapScenarioOperandKind(operand.index);
            ScenarioGameplayFlagTable *const flags = reinterpret_cast<ScenarioGameplayFlagTable *>(g_scenarioGameplayFlags);
            flags->entries[kind].value3 = value;
        }
        break;
    case 11:
        if (value < 0)
            value = 0;
        if (value > 3)
            value = 3;
        {
            std::int32_t kind = MapScenarioOperandKind(operand.index);
            ScenarioGameplayFlagTable *const flags = reinterpret_cast<ScenarioGameplayFlagTable *>(g_scenarioGameplayFlags);
            flags->entries[kind].value4 = value;
        }
        break;
    case 12:
        if (value < 0)
            value = 0;
        if (value > 1)
            value = 1;
        {
            std::int32_t kind = MapScenarioOperandKind(operand.index);
            ScenarioGameplayFlagTable *const flags = reinterpret_cast<ScenarioGameplayFlagTable *>(g_scenarioGameplayFlags);
            flags->entries[kind].value5 = value;
        }
        break;
    case 13:
        if (value < 0)
            value = 0;
        if (value > 15)
            value = 15;
        {
            std::int32_t kind = MapScenarioOperandKind(operand.index);
            ScenarioGameplayFlagTable *const flags = reinterpret_cast<ScenarioGameplayFlagTable *>(g_scenarioGameplayFlags);
            flags->entries[kind].value6 = value;
        }
        break;
    case 14:
        if (value < 0)
            value = 0;
        if (value > 1)
            value = 1;
        {
            std::int32_t kind = MapScenarioOperandKind(operand.index);
            ScenarioGameplayFlagTable *const flags = reinterpret_cast<ScenarioGameplayFlagTable *>(g_scenarioGameplayFlags);
            flags->entries[kind].value7 = value;
        }
        break;
    case 2:
        ClearOrSetShenmueFlags(operand.index, value);
        break;
    case 3:
        SetStoryFlag(operand.index, value);
        break;
    case 4:
        SetScenarioByteStat(operand.index, value);
        break;
    case 5:
        AssignScntGameDataOperand(operand.index, value);
        break;
    case 1:
    case 6:
        break;
    }
}

// @verified - d
std::int32_t EV_GetPlayerFlag(PlayerFlagReadMode mode, std::int32_t flag) {
    ScenarioValueOperand operand;
    switch (mode) {
    case PlayerFlagReadMode_Internal:
        operand.mode = 2;
        break;
    case PlayerFlagReadMode_Story:
        operand.mode = 3;
        break;
    case PlayerFlagReadMode_Stat:
        operand.mode = 4;
        break;
    }
    operand.index = static_cast<std::int16_t>(flag);
    return ResolveScenarioValue(operand);
}

void EV_SetPlayerFlag(PlayerFlagWriteMode mode, std::int32_t flag, std::int32_t value) {
    ScenarioValueOperand operand;
    switch (mode) {
    case PlayerFlagWriteMode_Internal:
        operand.mode = 2;
        break;
    case PlayerFlagWriteMode_Story:
        operand.mode = 3;
        break;
    case PlayerFlagWriteMode_Stat:
        operand.mode = 4;
        break;
    }
    operand.index = static_cast<std::int16_t>(flag);
    AssignScenarioValue(operand, value);
}

// @verified - d
const std::byte *DecodeScntExpression(const std::byte *cursor, ScenarioFreeTalkCharacter *record) {
    ScenarioValueOperand stack[10];
    ScenarioValueOperand *head = stack + 10;
    for (;;) {
        const std::int32_t opcode = *cursor++;
        switch (opcode & 0xe0) {
        case 0x00:
            --head;
            head->mode = 2;
            head->index = ((opcode & 15) << 8) | *cursor++;
            break;
        case 0x20:
            --head;
            head->mode = 3;
            head->index = ((opcode & 15) << 8) | *cursor++;
            break;
        case 0x40: {
            --head;
            head->mode = 4;
            const std::int32_t value = ((opcode & 15) << 8) | *cursor++;
            head->index = value;
            if (opcode & 0x10) {
                head->mode = 1;
                head->index = -value;
            }
            break;
        }
        case 0x60:
            --head;
            head->mode = 1;
            head->index = ((opcode & 15) << 8) | *cursor++;
            if (opcode & 0x10) {
                head->index = (head->index << 8) | *cursor++;
                if (opcode & 8) {
                    head->index = ((head->index << 8) | *cursor++) & 0x3ffffff;
                    if (opcode & 4)
                        head->index = -head->index;
                }
            }
            break;
        case 0xa0:
            --head;
            head->mode = 5;
            head->index = *cursor++;
            break;
        case 0xc0: {
            --head;
            const std::int32_t index = ((opcode & 3) << 8) | *cursor++;
            if (index)
                head->index = index;
            else
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                head->index = static_cast<std::uint16_t>(record->savedStateIndex);
#else
                head->index = static_cast<std::int16_t>(record->savedStateIndex);
#endif
            switch (opcode & 0x1c) {
            case 4:
                head->mode = 7;
                break;
            case 8:
                head->mode = 8;
                break;
            case 12:
                head->mode = 9;
                break;
            case 16:
                head->mode = 10;
                break;
            case 20:
                head->mode = 11;
                break;
            case 24:
                head->mode = 12;
                break;
            case 28:
                head->mode = 13;
                break;
            default:
                head->mode = 14;
                break;
            }
            break;
        }
        case 0xe0: {
            --head;
            const std::int32_t index = ((opcode & 3) << 8) | *cursor++;
            switch (opcode & 0x1c) {
            case 0:
                head->mode = 15;
                head->index = index;
                break;
            case 4:
                head->mode = 6;
                if (index)
                    head->index = 0;
                else
                    head->index = record->name;
                break;
            default:
                head->mode = 1;
                head->index = index;
                break;
            }
            break;
        }
        case 0x80: {
            std::int32_t left, right;
            switch (opcode & 0x1f) {
            case 0:
                g_scntExpressionResult = ResolveScenarioValue(*head);
                goto done;
            case 1:
                AssignScenarioValue(head[1], ResolveScenarioValue(*head));
                ++head;
                break;
            case 2:
                AssignScenarioValue(*head, ResolveScenarioValue(*head) + 1);
                break;
            case 3:
                AssignScenarioValue(*head, ResolveScenarioValue(*head) - 1);
                break;
            case 4:
                head->index = !ResolveScenarioValue(*head);
                head->mode = 1;
                break;
            case 5:
                head[1].index = ResolveScenarioValue(head[1]) && ResolveScenarioValue(*head);
                head[1].mode = 1;
                ++head;
                break;
            case 6:
                head[1].index = ResolveScenarioValue(head[1]) || ResolveScenarioValue(*head);
                head[1].mode = 1;
                ++head;
                break;
            case 7:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left == right;
                head[1].mode = 1;
                ++head;
                break;
            case 8:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left != right;
                head[1].mode = 1;
                ++head;
                break;
            case 9:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left < right;
                head[1].mode = 1;
                ++head;
                break;
            case 10:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left <= right;
                head[1].mode = 1;
                ++head;
                break;
            case 11:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left > right;
                head[1].mode = 1;
                ++head;
                break;
            case 12:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left >= right;
                head[1].mode = 1;
                ++head;
                break;
            case 13:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left + right;
                head[1].mode = 1;
                ++head;
                break;
            case 14:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left - right;
                head[1].mode = 1;
                ++head;
                break;
            case 15:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left * right;
                head[1].mode = 1;
                ++head;
                break;
            case 16:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left / right;
                head[1].mode = 1;
                ++head;
                break;
            case 17:
                left = ResolveScenarioValue(head[1]);
                right = ResolveScenarioValue(*head);
                head[1].index = left % right;
                head[1].mode = 1;
                ++head;
                break;
            }
            break;
        }
        }
    }
done:
    return cursor;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
shen_name GetScenarioActorTypeName(std::int32_t isNpc, std::int32_t enabled) {
    if (enabled) {
        if (isNpc)
            return SHEN_NAME4('N', 'P', 'C', '_');
        return SHEN_NAME4('R', 'Y', 'O', '_');
    }
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ResetScenarioInteractionState() {
    g_scenarioLookActive = g_scenarioRyoAcknowledged = g_scenarioActionSystemRecord = 0;
    g_scenarioLookTargetReleased = g_scenarioLookCameraState = 0;
    g_scenarioLookLocationPending = g_scenarioLookReleaseRequested = g_scenarioLookAcknowledged = g_scenarioFaceForwardPending = 0;
    g_scenarioPlayerTurnPending = g_scenarioLetterShowPending = g_scenarioLetterHidePending = g_scenarioLetterVisible = 0;
    g_scenarioRetainedTalkByte = g_scenarioSpeakerPoseCaptured = 0;
    g_scenarioLastTurnAction = -1;
    g_scenarioPreviousPlayerTurnTarget = g_scenarioSpeakerChestHeight = g_scenarioSpeakerHeadHeight = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    g_scenarioEventContext->flags &= ~0x80U;
#endif
    for (std::int32_t index = 0; index < 8; ++index) {
        g_scenarioActionParticipants[index] = shen_name();
        g_scenarioParticipantMotionIds[index] = -1;
        g_scenarioRetainedParticipants[index] = g_scenarioParticipantWorldYaws[index] = g_scenarioParticipantEntityYaws[index] = 0;
        g_scenarioTurnPending[index] = g_scenarioParticipantTurnIssued[index] = g_scenarioLookReleasePending[index] = g_scenarioParticipantFlags[index] = 0;
        g_scenarioParticipantFacing[index] = 0;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void scenProcessCharacterActionQueue() {
    Character *first, *second;
    std::int32_t action;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::int8_t participant;
#endif
    for (std::int8_t index = 0; index < 8; ++index) {
        if (g_scenarioLookReleasePending[index]) {
            action = reinterpret_cast<std::int32_t>(ResolveScenarioTalkCharacter(g_scenarioLookReleaseNames[index]));
            if (action)
                g_scenarioLookReleasePending[index] = 0;
        }
    }
    if (g_scenarioLookLocationPending) {
        scenarioLookLocationFrames = static_cast<std::int8_t>(scenarioLookLocationFrames + 1);
        if (scenarioLookLocationFrames > 19) {
            g_scenarioLookLocationPending = 0;
            scenarioLookLocationFrames = 0;
            if (g_scenarioLookTargetReleased) {
                g_scenarioLookCameraState = -1;
                g_scenarioLookTargetReleased = 0;
            } else {
                g_scenarioLookCameraState = 1;
                camCtrlSetConversationFlag4000(1);
            }
            SetScenarioPlayerLookTarget(g_scenarioLookLocation,
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                0
#else
                1
#endif
            );
        }
    }
    if (SCENARIO_AUTHOR_CONTROL_ACTIVE && g_freeTalkVisibleCharacters[0] && g_freeTalkVisibleCharacters[1]) {
        first = ResolveScenarioTalkCharacter(g_freeTalkVisibleCharacters[0]);
        second = ResolveScenarioTalkCharacter(g_freeTalkVisibleCharacters[1]);
        if (first && second) {
            MotionWork *motion = charFindMotionwork(first);
            if (motion) {
                if (g_scenarioParticipantFacing[0] > 0) {
                    Vector3 position;
                    charaGetMotWorldPos(second, 5, &position);
                    mtwkUpdateWithPosition(motion, &position, 0x302);
                }
                if (g_scenarioParticipantFacing[0] < 0) {
                    mtwkUpdateWithPosition(motion, 0, 0);
                    g_scenarioParticipantFacing[0] = 0;
                }
            }
            motion = charFindMotionwork(second);
            if (motion) {
                if (g_scenarioParticipantFacing[1] > 0) {
                    Vector3 position;
                    charaGetMotWorldPos(first, 5, &position);
                    mtwkUpdateWithPosition(motion, &position, 0x302);
                }
                if (g_scenarioParticipantFacing[1] < 0) {
                    mtwkUpdateWithPosition(motion, 0, 0);
                    g_scenarioParticipantFacing[1] = 0;
                }
            }
        }
    }
    if (g_scenarioPlayerTurnPending)
        TurnScenarioPlayerTowardSpeaker();
    if (g_scenarioLetterShowPending) {
        scenarioLetterFrames = static_cast<std::int8_t>(scenarioLetterFrames + 1);
        if (scenarioLetterFrames > 24) {
            g_scenarioLetterShowPending = 0;
            scenarioLetterFrames = 0;
            const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
            Character *const ryo = control->ryo;
            Character *const letter = ResolveScenarioTalkCharacter(shen_name(SHEN_NAME4('L', 'E', 'T', 'R')));
            if (letter && ryo) {
                HLib::Task *const task = GetCharacterHandlerTask(letter);
                SetCharacterActive(letter, 1);
                if (task)
                    HLib::ResolveDeferredCallback(task);
                EV_SetCharDisplay(letter, CVM_DisplayEnabled, 1);
                g_scenarioLetterVisible = 1;
                if (IsOfThisVisibilityType(letter, CVM_DisplayEnabled)) {
                    Vector3 offset;
                    std::int32_t rotation[3];
                    rotation[1] = 25486;
                    rotation[2] = rotation[0] = 16384;
                    offset.x = 0.17f;
                    offset.y = 0.050000001f;
                    offset.z = -0.029999999f;
                    SetFixoDataForMotionWork(letter, ryo, 14, offset, rotation);
                }
                SetModePerCurrentStep(-1);
            }
        }
    } else if (g_scenarioLetterHidePending) {
        scenarioLetterFrames = static_cast<std::int8_t>(scenarioLetterFrames + 1);
        if (scenarioLetterFrames >
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            59
#else
            24
#endif
        ) {
            g_scenarioLetterHidePending = 0;
            scenarioLetterFrames = 0;
            second = ResolveScenarioTalkCharacter(shen_name(SHEN_NAME4('L', 'E', 'T', 'R')));
            if (second) {
                HLib::Task *const task = GetCharacterHandlerTask(second);
                SetCharacterActive(second, 0);
                if (task)
                    HLib::SetupTimedTask(task, 0);
                EV_SetCharDisplay(second, CVM_DisplayEnabled, 0);
                g_scenarioLetterVisible = 0;
            }
        }
    }
    if (g_scenarioLookReleaseRequested) {
        scenarioLookReleaseFrames = static_cast<std::int8_t>(scenarioLookReleaseFrames + 1);
        if (scenarioLookReleaseFrames > 29) {
            g_scenarioLookReleaseRequested = 0;
            scenarioLookReleaseFrames = 0;
            first = ResolveScenarioTalkCharacter(g_scenarioLookReleaseCharacter);
            if (first) {
                ResetNpcSpecialMotionLookTarget(g_scenarioLookReleaseCharacter);
                Vector3 zero;
                zero.x = zero.y = zero.z = 0.0f;
                SetEyeToChara(ResolveScenarioTalkCharacter(g_scenarioLookReleaseCharacter), &zero,
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    8,
#else
                    16,
#endif
                    0);
                g_scenarioLookActive = 0;
            }
        }
    }
    for (std::int8_t slot = 0; slot < 10; ++slot)
        if (g_scenarioTurnPending[slot])
            TurnScenarioParticipantToward(slot);
    if (g_scenarioFaceForwardPending)
        FaceScenarioParticipantsForward();
    for (;;) {
        ScenarioCharacterAction queued;
        if (static_cast<std::int32_t>(ReadScenarioActionQueue(g_scenarioActionQueueId, &queued, sizeof(queued))) <= 0)
            return;
        g_scenarioActionCharacter = queued.name;
        action = queued.action;
        SelectScenarioActionParticipants(queued.name);
        g_scenarioActionSystemRecord = static_cast<std::uint8_t>(IsSystemScenarioRecordName(g_scenarioActionCharacter));
        switch (action) {
        case -1:
            AcknowledgeScenarioPlayer(g_scenarioActionCharacter);
            break;
        case -8:
            RetireScenarioTalkParticipants(g_scenarioActionCharacter);
            break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        case 10:
        case 13:
        case 15:
        case 16:
            break;
#endif
        case -2:
            g_scenarioLookAcknowledged = 0;
            AcknowledgeScenarioLookRelease(g_scenarioActionCharacter);
            break;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        case -16:
            if (((g_scenarioEventContext->flags >> ScenarioAuthorControlBit) & 1U) == 0 && g_scenarioFaceForwardMode)
                g_scenarioFaceForwardPending = 1;
            g_scenarioFaceForwardMode = 0;
            break;
#endif
        }
        if (action - 40U <= 9U) {
            g_scenarioFacingCommandsIssued = g_scenarioNpcFacingIssued = 1;
            if (SCENARIO_AUTHOR_CONTROL_ACTIVE) {
                if (action == 40)
                    g_scenarioParticipantFacing[1] = 1;
            } else {
                QueueScenarioParticipantTurn(action);
                g_scenarioLastTurnAction = action;
            }
        } else if (action - 50U <= 9U) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            const std::int8_t participant = static_cast<std::int8_t>(action - 49U);
#else
            participant = static_cast<std::int8_t>(action - 49U);
#endif
            if (SCENARIO_AUTHOR_CONTROL_ACTIVE)
                g_scenarioParticipantFacing[participant] = -1;
            else
                ReleaseScenarioParticipantLook(g_scenarioActionParticipants[participant]);
        } else if (action - 140U <= 9U) {
            g_scenarioFacingCommandsIssued = g_scenarioPlayerFacingIssued = 1;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            const std::int8_t participant = static_cast<std::int8_t>(action - 139U);
#else
            participant = static_cast<std::int8_t>(action - 139U);
#endif
            if (SCENARIO_AUTHOR_CONTROL_ACTIVE)
                g_scenarioParticipantFacing[0] = participant;
            else {
                g_scenarioPlayerTurnTarget = g_scenarioActionParticipants[participant];
                g_scenarioPlayerTurnPending = 1;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                g_scenarioParticipantFlags[0] = 1;
#endif
            }
        } else if (action == 203) {
            if (SCENARIO_AUTHOR_CONTROL_ACTIVE)
                g_scenarioParticipantFacing[0] = -1;
            else {
                const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
                mtwkUpdateWithPosition(charFindMotionwork(control->ryo), 0, 0);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                g_scenarioParticipantFlags[0] = 0;
#endif
            }
        } else if (action - 20U <= 9U || action - 217U <= 29U || action - 120U <= 9U) {
            LookAtScenarioRecordLocation(action, g_scenarioActionCharacter);
        } else if (action == 13) {
            EndScenarioLocationLook(action, g_scenarioActionCharacter);
        } else if (action == 10) {
            if (!g_scenarioLetterVisible) {
                g_scenarioLetterShowPending = 1;
                SetScenarioLetterMotion(g_scenarioActionCharacter, 1);
            }
        } else if (action == 15) {
            if (g_scenarioLetterVisible) {
                g_scenarioLetterHidePending = 1;
                SetScenarioLetterMotion(g_scenarioActionCharacter, 0);
            }
        } else if (action == 200) {
            g_scenarioSuppressNpcFacing = 1;
        } else if (action == 201) {
            g_scenarioSuppressPlayerFacing = 1;
        } else if (action == 202) {
            g_scenarioLookTargetReleased = 1;
        } else if (action == 205) {
            ExecuteAicaCommand(0x800ab, 0, 0);
        } else if (action - 207U <= 9U) {
            plymRequestSpecialPoseSequence(action - 207);
        } else if (action == 16) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (!SCENARIO_AUTHOR_CONTROL_ACTIVE && g_scenarioFaceForwardMode)
                g_scenarioFaceForwardPending = 1;
            g_scenarioFaceForwardMode = !g_scenarioFaceForwardMode;
#else
            g_scenarioFaceForwardMode = 1;
#endif
        }
#if SHENMUE_DC_HOST
        std::int32_t acknowledgement[2] = {static_cast<std::int32_t>(g_scenarioActionCharacter), -10};
#else
        std::int32_t acknowledgement[2] = {g_scenarioActionCharacter, -10};
#endif
        WriteScenarioActionQueue(g_scenarioAcknowledgementQueueId, acknowledgement, sizeof(acknowledgement));
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void FaceScenarioParticipantsForward() {
    for (std::int32_t index = 0; index < 8; ++index) {
        if (g_scenarioParticipantFlags[index])
            continue;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (ScenarioCharacterIsRyo(g_scenarioActionParticipants[index]))
            continue;
#endif
        Character *const character = ResolveScenarioTalkCharacter(g_scenarioActionParticipants[index]);
        if (!character)
            continue;
        Vector3 position;
        charaGetMotWorldPos(character, 5, &position);
        const std::uint32_t yaw = shenGetRotYFromNode(character);
        position.x -= dc::sdk::SinFixed(yaw);
        position.z -= dc::sdk::CosFixed(yaw);
        RequestNpcSpecialMotionTarget(g_scenarioActionParticipants[index], &position);
        g_scenarioParticipantFlags[index] = 1;
    }
    g_scenarioFaceForwardPending = 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void QueueScenarioParticipantTurn(std::int32_t action) {
    const std::int32_t pair = action - 41;
    std::int32_t source, target;
    if (pair < 0) {
        source = 1;
        target = 0;
    } else {
        source = pair / 3 + 1;
        target = pair % 3;
        if (source <= target)
            ++target;
    }
    g_scenarioTurnSource = g_scenarioActionParticipants[source];
    g_scenarioTurnTarget = g_scenarioActionParticipants[target];
    g_scenarioTurnPending[action - 40] = 1;
    g_scenarioTurnSources[action - 40] = g_scenarioTurnSource;
    g_scenarioTurnTargets[action - 40] = g_scenarioTurnTarget;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void TurnScenarioParticipantToward(std::int32_t slot) {
    if (!g_scenarioSpeakerPoseCaptured) {
        CaptureScenarioSpeakerPose();
        g_scenarioSpeakerPoseCaptured = 1;
    }
    std::int32_t participant = 0;
    for (std::int8_t index = 0; index < 8; ++index)
        if (g_scenarioTurnSources[slot] == g_scenarioActionParticipants[index])
            participant = index;
    Vector3 position;
    position.x = position.y = position.z = 0.0f;
    Character *const target = ResolveScenarioTalkCharacter(g_scenarioTurnTargets[slot]);
    if (target)
        charaGetMotWorldPos(target, 5, &position);
    g_scenarioParticipantTurnIssued[slot] = 1;
    RequestNpcSpecialMotionTarget(g_scenarioTurnSources[slot], &position);
    SetEyeToChara(ResolveScenarioTalkCharacter(g_scenarioTurnSources[slot]), &position, kScenarioTalkGameJam ? 8 : 16, 2);
    g_scenarioParticipantFlags[participant] = 1;
    if (g_scenarioLookActive)
        RequestScenarioLookRelease(g_scenarioTurnSources[slot]);
    g_scenarioTurnPending[slot] = 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void ReleaseScenarioParticipantLook(shen_name name) {
    if (g_scenarioLookActive)
        RequestScenarioLookRelease(name);
    Vector3 zero;
    zero.x = zero.y = zero.z = 0.0f;
    for (std::int8_t index = 0; index < 8; ++index) {
        if (g_scenarioActionParticipants[index] != name)
            continue;
        if (!g_scenarioParticipantFlags[index])
            return;
        g_scenarioLookReleaseNames[index] = name;
        g_scenarioLookReleasePending[index] = 1;
        ResetNpcSpecialMotionTarget(name);
        SetEyeToChara(ResolveScenarioTalkCharacter(name), &zero, kScenarioTalkGameJam ? 8 : 16, 0);
        g_scenarioParticipantFlags[index] = 0;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void LookAtScenarioRecordLocation(std::int32_t action, shen_name name) {
    if (!ResolveScenarioTalkCharacter(name))
        return;
    std::int32_t location;
    if (static_cast<std::uint32_t>(action) - 20U <= 9U)
        location = action - 20;
    else if (static_cast<std::uint32_t>(action) - 217U <= 29U)
        location = action - 207;
    else
        location = action - 120;
    const ScenarioFreeTalkCharacter *const record = FindScenarioFreeTalkCharacter(name);
    if (!record)
        return;
    g_scenarioLookLocation = location < 0 || location >= static_cast<std::int8_t>(
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        record->participantCount
#else
        record->locationCount
#endif
    ) ?
        &g_scenarioDefaultLookLocation :
        reinterpret_cast<const Vector3 *>(record->locations) + location;
    RequestNpcSpecialMotionLookTarget(name, g_scenarioLookLocation);
    SetEyeToChara(ResolveScenarioTalkCharacter(name), g_scenarioLookLocation,
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        8,
#else
        16,
#endif
        2);
    g_scenarioLookLocationPending = 1;
    g_scenarioLookActive = 1;
    g_scenarioLookTargetActive = 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void SetScenarioPlayerLookTarget(const Vector3 *position, std::int32_t mode) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (mode)
        plymSetSpecialModeTargetPosition(position, 0);
    else
        plymSetSpecialModeTargetPosition(position, 1);
#else
    std::uint8_t targetMode;
    if (!mode)
        targetMode = g_scenarioPlayerLookTargetPending ? 2 : 0;
    else
        targetMode = 1;
    plymSetSpecialModeTargetPosition(position, targetMode);
    g_scenarioPlayerLookTargetPending = 0;
#endif
    const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    SetEyeToChara(control->ryo, position, kScenarioTalkGameJam ? 8 : 16, 2);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void RequestScenarioLookRelease(shen_name name) {
    g_scenarioLookReleaseRequested = 1;
    g_scenarioLookReleaseCharacter = name;
    g_scenarioLookActive = 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void EndScenarioLocationLook(std::int32_t action, shen_name name) {
    if (action >= 0) {
        RequestScenarioLookRelease(name);
        g_scenarioLookCameraState = 0;
        camCtrlSetConversationFlag4000(0);
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void SetScenarioLetterMotion(shen_name name, std::int8_t show) {
    if (name) {
        if (show)
            plymBeginSpecialTargetMotionSequence(shen_name(SHEN_NAME4('L', 'E', 'T', 'R')));
        else
            plymContinueSpecialTargetMotionSequence();
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void AcknowledgeScenarioPlayer(shen_name name) {
    const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    if (control->ryo) {
        if (!g_scenarioRyoAcknowledged)
            g_scenarioRyoAcknowledged = 1;
#if SHENMUE_DC_HOST
        std::int32_t acknowledgement[2] = {static_cast<std::int32_t>(name), -1};
#else
        std::int32_t acknowledgement[2] = {name, -1};
#endif
        WriteScenarioActionQueue(g_scenarioAcknowledgementQueueId, acknowledgement, sizeof(acknowledgement));
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void AcknowledgeScenarioLookRelease(shen_name name) {
    if (g_scenarioLookActive)
        RequestScenarioLookRelease(name);
#if SHENMUE_DC_HOST
    std::int32_t acknowledgement[2] = {static_cast<std::int32_t>(name), -2};
#else
    std::int32_t acknowledgement[2] = {name, -2};
#endif
    WriteScenarioActionQueue(g_scenarioAcknowledgementQueueId, acknowledgement, sizeof(acknowledgement));
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static inline void HideScenarioLetter() {
    Character *const letter = ResolveScenarioTalkCharacter(shen_name(SHEN_NAME4('L', 'E', 'T', 'R')));
    if (letter) {
        HLib::Task *const task = GetCharacterHandlerTask(letter);
        SetCharacterActive(letter, 0);
        if (task)
            HLib::SetupTimedTask(task, 0);
        EV_SetCharDisplay(letter, CVM_DisplayEnabled, 0);
    }
    g_scenarioLetterVisible = 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void RetireScenarioTalkParticipants(shen_name name) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint32_t cleared = 0;
#endif
    Vector3 zero;
    zero.x = zero.y = zero.z = 0.0f;
    for (std::int8_t index = 0; index < g_freeTalkVisibleCharacterCount; ++index) {
        if (g_freeTalkVisibleCharacters[index]) {
            if (!ScenarioCharacterIsRyo(g_freeTalkVisibleCharacters[index])) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                if (g_scenarioParticipantFlags[index])
                    ResetNpcSpecialMotionTarget(g_freeTalkVisibleCharacters[index]);
#endif
                EndNpcSpecialMotion(g_freeTalkVisibleCharacters[index]);
            }
            Character *const character = ResolveScenarioTalkCharacter(g_freeTalkVisibleCharacters[index]);
            if (SCENARIO_AUTHOR_CONTROL_ACTIVE && character)
                mtwkUpdateWithPosition(charFindMotionwork(character), 0, 0);
            if (character) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                SetEyeToChara(character, &zero, 8, 0);
#else
                SetEyeToChara(character, &zero, 16, 0);
#endif
                if (ScenarioCharacterIsRyo(g_freeTalkVisibleCharacters[index]))
                    SelectCharacterFacialNode(character, 0);
                SetHighModelAndFaceFlagsForChara(character, 0, 10, 1.0f);
                SetFaceFlagsForChara(character, 1);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                ResetScenarioCharacterFacialClip(character);
#endif
                CharacterHandComponent *hand = AllocateHNDR(character);
                if (hand)
                    SetCharacterHandRegionEnabled(hand, 0, 0, -1);
                hand = AllocateHNDL(character);
                if (hand)
                    SetCharacterHandRegionEnabled(hand, 0, 0, -1);
            }
        }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        g_freeTalkVisibleCharacters[index] = cleared = 0;
        g_scenarioParticipantFaceLooks[index] = cleared;
        g_scenarioParticipantFacing[index] = cleared;
#else
        g_freeTalkVisibleCharacters[index] = shen_name();
        g_scenarioParticipantFaceLooks[index] = 0;
        g_scenarioParticipantFacing[index] = 0;
        g_scenarioParticipantFlags[index] = 0;
#endif
    }
    g_freeTalkVisibleCharacterCount = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    SetPlayerSpecialMode(0);
#else
    plymEndSpecialMode(0);
#endif
    g_scenarioFaceForwardMode = g_scenarioFacingCommandsIssued = g_scenarioPlayerFacingIssued = g_scenarioNpcFacingIssued =
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        g_scenarioPlayerLookTargetPending =
#endif
        g_scenarioSuppressPlayerFacing = g_scenarioSuppressNpcFacing = 0;
    if (g_scenarioLetterVisible)
        HideScenarioLetter();
    ResetScenarioInteractionState();
#if SHENMUE_DC_HOST
    std::int32_t acknowledgement[2] = {static_cast<std::int32_t>(name), -8};
#else
    std::int32_t acknowledgement[2] = {name, -8};
#endif
    WriteScenarioActionQueue(g_scenarioAcknowledgementQueueId, acknowledgement, sizeof(acknowledgement));
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void SelectScenarioActionParticipants(shen_name name) {
    const shen_name *const participants = GetScenarioFreeTalkParticipants(name);
    shen_name participant;
    if (participants)
        for (std::int8_t index = 0; index < 8 && (participant = participants[index]) != 0; ++index)
            g_scenarioActionParticipants[index] = participant;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void TurnScenarioPlayerTowardSpeaker() {
    Character *character;
    Vector3 position, blended;
    if (!g_scenarioSpeakerPoseCaptured) {
        CaptureScenarioSpeakerPose();
        g_scenarioSpeakerPoseCaptured = 1;
    }
    if (scenarioPlayerTurnFrameLimit == -1)
        scenarioPlayerTurnFrameLimit = 20;
    if (g_scenarioPlayerTurnTarget != g_scenarioPreviousPlayerTurnTarget && g_scenarioPreviousPlayerTurnTarget) {
        character = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask))->ryo;
        if (character) {
            Vector3 current, old;
            SolveRyoMatrix(CHARACTER_NAME_RYO, g_scenarioPlayerTurnTarget, shenGetRotYFromNode(character), &current);
            SolveRyoMatrix(CHARACTER_NAME_RYO, g_scenarioPreviousPlayerTurnTarget, shenGetRotYFromNode(character), &old);
            if (current.z * old.z < 0.0f)
                scenarioPlayerTurnAround = 1;
            else {
                scenarioPlayerTurnAround = 0;
                g_scenarioPreviousPlayerTurnTarget = 0;
            }
        }
    }
    if (scenarioPlayerTurnFrames == scenarioPlayerTurnFrameLimit) {
        g_scenarioPlayerTurnPending = 0;
        scenarioPlayerTurnFrames = 0;
        scenarioPlayerTurnFrameLimit = -1;
        g_scenarioPreviousPlayerTurnTarget = g_scenarioPlayerTurnTarget;
        return;
    }
    if (scenarioPlayerTurnAround) {
        character = ResolveScenarioTalkCharacter(g_scenarioPlayerTurnTarget);
        if (character) {
            Vector3 targetPosition;
            charaGetMotWorldPos(character, 5, &targetPosition);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            SetScenarioPlayerLookTarget(&targetPosition, 1);
#else
            SetScenarioPlayerLookTarget(&targetPosition, 0);
#endif
            g_scenarioPlayerTurnPending = 0;
            scenarioPlayerTurnFrames = 0;
            scenarioPlayerTurnAround = 0;
            return;
        }
    }
    scenarioPlayerTurnFrames = static_cast<std::int8_t>(scenarioPlayerTurnFrames + 1);
    character = ResolveScenarioTalkCharacter(g_scenarioPlayerTurnTarget);
    if (character) {
        charaGetMotWorldPos(character, 5, &position);
        blended.x = g_scenarioSpeakerPosition.x -
            static_cast<float>(scenarioPlayerTurnFrames) / static_cast<float>(scenarioPlayerTurnFrameLimit) * (g_scenarioSpeakerPosition.x - position.x);
        blended.y = g_scenarioSpeakerPosition.y -
            static_cast<float>(scenarioPlayerTurnFrames) / static_cast<float>(scenarioPlayerTurnFrameLimit) * (g_scenarioSpeakerPosition.y - position.y);
        blended.z = g_scenarioSpeakerPosition.z -
            static_cast<float>(scenarioPlayerTurnFrames) / static_cast<float>(scenarioPlayerTurnFrameLimit) * (g_scenarioSpeakerPosition.z - position.z);
        blended = position;
        g_scenarioSpeakerPosition = blended;
        g_scenarioPlayerTurnPending = 0;
        scenarioPlayerTurnFrames = 0;
        scenarioPlayerTurnFrameLimit = -1;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        SetScenarioPlayerLookTarget(&blended, 1);
#else
        SetScenarioPlayerLookTarget(&blended, 0);
#endif
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void CaptureScenarioSpeakerPose() {
    Character *character;
    for (std::int8_t index = 0; index < 8; ++index) {
        character = ResolveScenarioTalkCharacter(g_scenarioActionParticipants[index]);
        if (!character)
            continue;
        MotionWork *const motion = charFindMotionwork(character);
        if (!motion)
            continue;
        g_scenarioParticipantMotionIds[index] = mtwkGetAnimationId(motion, LowerBody);
        g_scenarioParticipantWorldYaws[index] = shenGetRotYFromNode(character);
        g_scenarioParticipantEntityYaws[index] = mtwkGetEntityYaw(motion);
    }
    character = ResolveScenarioTalkCharacter(g_scenarioActionCharacter);
    if (character)
        charaGetMotWorldPos(character, 5, &g_scenarioSpeakerPosition);
    const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    character = control->ryo;
    if (character)
        charaGetMotWorldPos(character, 5, &g_scenarioPlayerPosition);
    character = ResolveScenarioTalkCharacter(g_scenarioActionCharacter);
    if (character) {
        Vector3 position;
        charaGetMotWorldPos(character, 22, &position);
        g_scenarioSpeakerHeadHeight = position.y;
        charaGetMotWorldPos(character, 27, &position);
        g_scenarioSpeakerChestHeight = position.y;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SolveRyoMatrix(shen_name origin, shen_name other, std::int32_t yaw, Vector3 *result) {
    Character *const first = ResolveScenarioTalkCharacter(origin);
    if (!first)
        return;
    Vector3 originPosition;
    GetCharacterLocalPosition(first, &originPosition);
    Character *const second = ResolveScenarioTalkCharacter(other);
    if (!second)
        return;
    Vector3 otherPosition;
    GetCharacterLocalPosition(second, &otherPosition);
    Matrix4x4 frame;
    matrix_stack::PushUnitMatrix();
    matrix_stack::TranslateVector(&originPosition);
    Matrix4x4::RotateAroundY_Wrapper(yaw);
    matrix_stack::GetMatrix(&frame);
    matrix_stack::InvertMatrix(&frame);
    PopCurrentMatrix(1);
    matrix_stack::PushUnitMatrix();
    matrix_stack::LoadMatrix(&frame);
    Matrix4x4::TransformPoint(otherPosition, *result);
    PopCurrentMatrix(1);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SpawnMoveScroll() {
    std::int32_t index;
    MT7Model *model;
    for (index = 0; index < 7; ++index)
        g_scenarioStepModels[index] = 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (static_cast<std::int32_t>(GetCurrentStep()) > 369999)
        return;
#endif
    Character *const character = AddCharacterHandler(3);
    if (!character)
        return;
    const MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    CreateScenarioCharacterId(control->scenarioTask, SHEN_NAME(LETR), character);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    AttachReflectorBoardComponent(character, 1);
#endif
    AllocateFIXO(character);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    void *data = shenLoadFile(&scenarioMiscDirectory[0], "TMEM200G.MT7", SHEN_NAME(LETR));
#else
    void *data = shenLoadFile(&scenarioMiscDirectory[0], "TMEMH00G.MT7", SHEN_NAME(LETR));
#endif
    if (data) {
        model = InitializeMT7Model(data);
        if (model) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            InitializeObject(model->root);
#endif
            for (index = 0; index < 7; ++index)
                g_scenarioStepModels[index] = model->root;
        }
    }
    if (static_cast<std::int32_t>(GetCurrentStep()) <= 49999) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        data = shenLoadFile(&scenarioMiscDirectory[0], "LMAL200G.MT7", SHEN_NAME(LETR));
#else
        data = shenLoadFile(&scenarioMiscDirectory[0], "LMALH00G.MT7", SHEN_NAME(LETR));
#endif
        if (data) {
            model = InitializeMT7Model(data);
            if (model) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                InitializeObject(model->root);
#endif
                g_scenarioStepModels[0] = model->root;
            }
        }
    }
    if (static_cast<std::int32_t>(GetCurrentStep()) <= 119999) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        data = shenLoadFile(&scenarioMiscDirectory[0], "ABR02MPG.MT7", SHEN_NAME(LETR));
#else
        data = shenLoadFile(&scenarioMiscDirectory[0], "ABR0HMPG.MT7", SHEN_NAME(LETR));
#endif
        if (data) {
            model = InitializeMT7Model(data);
            if (model) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                InitializeObject(model->root);
#endif
                g_scenarioStepModels[2] = model->root;
            }
        }
    } else {
        if (static_cast<std::int32_t>(GetCurrentStep()) <= 359999) {
            data = shenLoadFile(&scenarioMiscDirectory[0], "PSF72AWG.MT7", SHEN_NAME(LETR));
            if (data) {
                model = InitializeMT7Model(data);
                if (model) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    InitializeObject(model->root);
#endif
                    g_scenarioStepModels[3] = model->root;
                }
            }
            data = shenLoadFile(&scenarioMiscDirectory[0], "PSF6200G.MT7", SHEN_NAME(LETR));
            if (data) {
                model = InitializeMT7Model(data);
                if (model) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    InitializeObject(model->root);
#endif
                    g_scenarioStepModels[4] = model->root;
                }
            }
            data = shenLoadFile(&scenarioMiscDirectory[0], "PSF3200G.MT7", SHEN_NAME(LETR));
            if (data) {
                model = InitializeMT7Model(data);
                if (model) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    InitializeObject(model->root);
#endif
                    g_scenarioStepModels[5] = model->root;
                }
            }
        }
        if (static_cast<std::int32_t>(GetCurrentStep()) <= 369999) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            data = shenLoadFile(&scenarioMiscDirectory[0], "HKSM201G.MT7", SHEN_NAME(LETR));
#else
            data = shenLoadFile(&scenarioMiscDirectory[0], "HKSMH01G.MT7", SHEN_NAME(LETR));
#endif
            if (data) {
                model = InitializeMT7Model(data);
                if (model) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    InitializeObject(model->root);
#endif
                    g_scenarioStepModels[6] = model->root;
                }
            }
        }
    }
    SetModePerCurrentStep(-1);
    SetCharacterAlpha(character, 0.0f);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SetModePerCurrentStep(std::int32_t mode) {
    Character *const character = ResolveScenarioTalkCharacter(SHEN_NAME(LETR));
    if (!character)
        return;
    if (mode < 0) {
        if (static_cast<std::int32_t>(GetCurrentStep()) <= 49999)
            mode = 0;
        else if (static_cast<std::int32_t>(GetCurrentStep()) <= 109999)
            mode = 1;
        else if (static_cast<std::int32_t>(GetCurrentStep()) <= 119999)
            mode = 2;
        else if (static_cast<std::int32_t>(GetCurrentStep()) <= 349999)
            mode = 1;
        else if (static_cast<std::int32_t>(GetCurrentStep()) <= 359999) {
            if (g_scenarioSelectedFollowFlag == 347)
                mode = 3;
            else if (g_scenarioSelectedFollowFlag == 348)
                mode = 4;
            else if (g_scenarioSelectedFollowFlag == 349)
                mode = 5;
            else
                mode = 1;
        } else if (static_cast<std::int32_t>(GetCurrentStep()) <= 369999)
            mode = 6;
        else
            mode = 1;
    }
    character->model = g_scenarioStepModels[mode];
}
#endif

shen_name FindMapRegionName(const Vector3 *position) {
    shen_name name = shen_name();
    std::int32_t index;
    for (index = 0; !name && mapRegions[index].name; ++index) {
        if (g_currentMap == mapRegions[index].map) {
            if (999.0f > mapRegions[index].bounds[3]) {
                if (!(position->x < mapRegions[index].bounds[0]) && !(position->x > mapRegions[index].bounds[2]) &&
                    !(position->z < mapRegions[index].bounds[1]) && !(position->z > mapRegions[index].bounds[3]))
                    name = mapRegions[index].name;
            } else
#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                if (999.0f > mapRegions[index].bounds[2])
#endif
            {
                const float x = position->x - mapRegions[index].bounds[0], z = position->z - mapRegions[index].bounds[1];
                if (mapRegions[index].bounds[2] > NativeSqrt(x * x + z * z))
                    name = mapRegions[index].name;
            }
#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            else {
                if (!(mapRegions[index].bounds[0] > position->y) && !(mapRegions[index].bounds[1] < position->y))
                    name = mapRegions[index].name;
            }
#endif
        }
    }
    for (index = 0; !name && mapRegionFallbacks[index].name; ++index)
        if (g_currentMap == mapRegionFallbacks[index].map)
            name = mapRegionFallbacks[index].name;
    return name;
}

void RebuildScenarioEventObjectMapNames() {
    Vector3 position;
    plymUpdatePlayerSearchLocation(&position);
#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    shen_name region;
    g_mapRegionNames[0] = region = FindMapRegionName(&position);
#else
    g_mapRegionNames[0] = FindMapRegionName(&position);
#endif
    std::int32_t count = g_mapRegionNames[0] != 0;
    for (std::int32_t index = 0; mapRegionRelations[index].name; ++index) {
        if (
#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            (g_currentMap == mapRegionRelations[index].map || region == mapRegionRelations[index].map)
#else
            g_currentMap == mapRegionRelations[index].map
#endif
            && count < 6)
            g_mapRegionNames[count++] = mapRegionRelations[index].name;
    }
    while (count < 6)
        g_mapRegionNames[count++] = shen_name();
}

// @verified - d
shen_name scenFindMapRegionName(const Vector3 *position) {
    shen_name name;
    if (!position)
        name = g_mapRegionNames[0];
    else
        name = FindMapRegionName(position);
    return name;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t GetVertexBufferUsedBytes() {
    return dc::sdk::g_systemMetrics[5];
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
__attribute__((noipa)) std::uint32_t DebugMenuInputBlockedNullsub() {
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void AssignEventPrintPointers();
#endif

namespace {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void PrintSupportMetric(const char *format, ...) {
    char text[256];
    std::va_list arguments;
    va_start(arguments, format);
    std::vsprintf(text, format, arguments);
    va_end(arguments);
    if (!(g_inputBuffer[3].pressedPriority & 4U))
        shenmue_s2_event_DebugLogToScreen(text);
}
#endif

} // namespace

namespace {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DisplaySystemMetrics() {
    supportIptCurrent = dc::sdk::g_systemMetrics[5];
    if (supportIptMaximum < supportIptCurrent)
        supportIptMaximum = supportIptCurrent;
    if (supportIptMinimum > supportIptCurrent)
        supportIptMinimum = supportIptCurrent;
    if (g_inputBuffer[3].pressedPriority & 0x200U) {
        supportIptMaximum = supportIptCurrent;
        supportIptMinimum = supportIptCurrent;
    }
    if (g_inputBuffer[3].pressedPriority & 0x400U) {
        supportMetricsPage = static_cast<std::int32_t>(static_cast<std::uint32_t>(supportMetricsPage) + 1U);
        if (supportMetricsPage > 3)
            supportMetricsPage = 0;
    }
    switch (supportMetricsPage) {
    case 0:
        SetDebugScreenTextPosition(1, 25);
        PrintSupportMetric("Max : 0x%x\n", static_cast<unsigned>(supportIptMaximum));
        PrintSupportMetric("Rel : 0x%x\n", static_cast<unsigned>(supportIptCurrent));
        PrintSupportMetric("Min : 0x%x\n", static_cast<unsigned>(supportIptMinimum));
        break;
    case 1:
        SetDebugScreenTextPosition(2, 10);
        PrintSupportMetric("ITPBase      : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[0]));
        PrintSupportMetric("ITPLimit     : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[3]));
        PrintSupportMetric("ITPCurrent   : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[5]));
        PrintSupportMetric("OBJBase      : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[1]));
        PrintSupportMetric("OBJLimit     : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[4]));
        PrintSupportMetric("IVBS Opaque  : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[32]));
        PrintSupportMetric("IVBS OpaqueM : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[33]));
        PrintSupportMetric("IVBS Trans   : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[34]));
        PrintSupportMetric("IVBS TransM  : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[35]));
        PrintSupportMetric("IVBS Punch   : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[36]));
        PrintSupportMetric("MVBS Opaque  : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[37]));
        PrintSupportMetric("MVBS OpaqueM : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[38]));
        PrintSupportMetric("MVBS Trans   : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[39]));
        PrintSupportMetric("MVBS TransM  : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[40]));
        PrintSupportMetric("MVBS Punch   : 0x%x\n", static_cast<unsigned>(dc::sdk::g_systemMetrics[41]));
        break;
    case 2: {
        std::size_t total, largest, waste;
        QueryFreeTextureMemory(&total, &largest);
        SetDebugScreenTextPosition(2, 5);
        PrintSupportMetric("FreeTexture  : %d\n", static_cast<int>(total));
        PrintSupportMetric("MaxBlockSize : %d\n", static_cast<int>(largest));
        HLib::AnalyzeFreeList(&total, &largest, &waste);
        PrintSupportMetric("Heap Rest    : %d\n", static_cast<int>(total));
        PrintSupportMetric("Heap Max     : %d\n", static_cast<int>(largest));
        PrintSupportMetric("Heap Waste   : %d\n", static_cast<int>(waste));
        break;
    }
    }
}
#endif

} // namespace

namespace {

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM || defined(SHENMUE_TARGET_S2_DC_US)
// @verified - d
void DisplayFlagInfo(SupportTaskData *data) {
    if (g_inputBuffer[3].pressedPriority & 0x200U) {
        if (data->markedFlag == data->flagIndex)
            data->markedFlag = -1;
        else
            data->markedFlag = data->flagIndex;
    }
    std::int32_t step = 0;
    if (g_inputBuffer[3].repeatedPresses & 0x4000U)
        step = -1;
    if (static_cast<std::int16_t>(g_inputBuffer[3].repeatedPresses) < 0)
        step = 1;
    if (g_inputBuffer[3].held & 4U)
        step *= 10;
    if (g_inputBuffer[3].held & 2U)
        step *= 100;
    data->flagIndex = static_cast<std::int32_t>(static_cast<std::uint32_t>(data->flagIndex) + static_cast<std::uint32_t>(step));
    if (data->flagIndex < 0)
        data->flagIndex = 0;
    else if (data->flagIndex > 4095)
        data->flagIndex = 4095;
    std::int32_t value = GetInternalFlag(data->flagIndex);
    if (g_inputBuffer[3].pressedPriority & 0x400U) {
        value ^= 1;
        if (data->markedFlag == -1)
            ClearOrSetShenmueFlags(data->flagIndex, value);
        else if (data->flagIndex >= data->markedFlag) {
            for (std::int32_t flag = data->markedFlag; flag <= data->flagIndex; ++flag)
                ClearOrSetShenmueFlags(flag, value);
        } else {
            for (std::int32_t flag = data->flagIndex; flag <= data->markedFlag; ++flag)
                ClearOrSetShenmueFlags(flag, value);
        }
    }
    SetDebugScreenTextPosition(2, 4);
    shenmue_s2_event_DebugLogToScreen("%d\n", static_cast<int>(data->flagIndex));
    if (value)
        shenmue_s2_event_DebugLogToScreen("ON");
    else
        shenmue_s2_event_DebugLogToScreen("OFF");
    if (data->markedFlag != -1) {
        SetDebugScreenTextPosition(2, 6);
        shenmue_s2_event_DebugLogToScreen("MARK %d", static_cast<int>(data->markedFlag));
    }
}
#endif

} // namespace

#if defined(SHENMUE_TARGET_S2_DC_US)
void SUPP_Callback(void *parameter) {
    SetDebugScreenTextPosition(2, 2);
    switch (currentDebugMenuPage) {
    case 1: {
        shenmue_s2_event_DebugLogToScreen("[ MONEY ]\n\n");
        std::int32_t moneySteps[6] = {100000, 10000, 1000, 100, 10, 1};
        if (g_inputBuffer[3].repeatedPresses & 0x4000U) {
            if (supportMoneyDigit > 0)
                --supportMoneyDigit;
        }
        if (static_cast<std::int16_t>(g_inputBuffer[3].repeatedPresses) < 0) {
            if (supportMoneyDigit <= 4)
                ++supportMoneyDigit;
        }
        if (g_inputBuffer[3].repeatedPresses & 0x1000U)
            g_nativePlayerStats.cash += moneySteps[supportMoneyDigit];
        if (g_inputBuffer[3].repeatedPresses & 0x2000U)
            g_nativePlayerStats.cash -= moneySteps[supportMoneyDigit];
        if (g_nativePlayerStats.cash > 999999)
            g_nativePlayerStats.cash = 999999;
        if (g_nativePlayerStats.cash < 0)
            g_nativePlayerStats.cash = 0;
        SetDebugScreenTextPosition(20, 2);
        shenmue_s2_event_DebugLogToScreen("%06d", g_nativePlayerStats.cash);
        SetDebugScreenTextPosition(supportMoneyDigit + 20, 3);
        shenmue_s2_event_DebugLogToScreen("-");
        break;
    }
    case 2: {
        shenmue_s2_event_DebugLogToScreen("[ TIME ]\n\n");
        std::int32_t step = 1;
        if (g_inputBuffer[3].held & 0x400U)
            step = 2;
        if (g_inputBuffer[3].held & 0x200U)
            step *= 4;
        if (static_cast<std::int16_t>(g_inputBuffer[3].held) < 0) {
            shenAdjustCurrentTimeByMinutes(static_cast<std::int16_t>(step));
            shenmue_s2_event_DebugLogToScreen("+%d minute", static_cast<int>(step));
        }
        if (g_inputBuffer[3].held & 0x4000U) {
            shenAdjustCurrentTimeByMinutes(static_cast<std::int16_t>(-step));
            shenmue_s2_event_DebugLogToScreen("-%d minute", static_cast<int>(step));
        }
        if (g_inputBuffer[3].held & 2U) {
            shenSetTimeSimulationTo(0);
            shenmue_s2_event_DebugLogToScreen("time stop");
        }
        if (g_inputBuffer[3].held & 4U) {
            shenSetTimeSimulationTo(1);
            shenmue_s2_event_DebugLogToScreen("time move");
        }
        break;
    }
    case 4:
        shenmue_s2_event_DebugLogToScreen("[ FLAG ]\n");
        DisplayFlagInfo(static_cast<SupportTaskData *>(parameter));
        break;
    case 3:
        shenmue_s2_event_DebugLogToScreen("[ EVENT ]\n");
        AssignEventPrintPointers();
        break;
    case 5: {
        shenmue_s2_event_DebugLogToScreen("[ STEP ]\n");
        std::int32_t step = static_cast<std::int32_t>(GetCurrentStep());
        if ((g_inputBuffer[3].repeatedPresses & 0x1000U) && step <= 2999999)
            step += 10000;
        if ((g_inputBuffer[3].repeatedPresses & 0x2000U) && step > 9999)
            step -= 10000;
        if (static_cast<std::int16_t>(g_inputBuffer[3].repeatedPresses) < 0 && step <= 2999999)
            step += 100;
        if ((g_inputBuffer[3].repeatedPresses & 0x4000U) && step > 99)
            step -= 100;
        if ((g_inputBuffer[3].repeatedPresses & 4U) && step <= 2999999)
            ++step;
        if ((g_inputBuffer[3].repeatedPresses & 2U) && step > 0)
            --step;
        SetSTEP(step);
        DisplayStepInfo();
        break;
    }
    case 6:
        if (IsSaveAllowed())
            return;
        shenmue_s2_event_DebugLogToScreen("[ SAVE ]\n\nPRESS A BUTTON\n");
        if (g_inputBuffer[3].pressedPriority & 0x400U)
            StartShowScreenOfId(1);
        break;
    case 7:
        shenmue_s2_event_DebugLogToScreen("[ SYSTEM METRICS ]\n\n");
        DisplaySystemMetrics();
        break;
    }
    if (!currentDebugMenuPage) {
        if (g_inputBuffer[3].pressedPriority & 0x800U)
            currentDebugMenuPage = 1;
        return;
    }
    if (DebugMenuInputBlockedNullsub())
        return;
    if (g_inputBuffer[3].pressedPriority & 0x80U) {
        currentDebugMenuPage = static_cast<std::int32_t>(static_cast<std::uint32_t>(currentDebugMenuPage) + 1U);
        if (static_cast<std::uint32_t>(currentDebugMenuPage) > 7U)
            currentDebugMenuPage = 1;
    }
    if (g_inputBuffer[3].pressedPriority & 0x40U) {
        currentDebugMenuPage = static_cast<std::int32_t>(static_cast<std::uint32_t>(currentDebugMenuPage) - 1U);
        if (!currentDebugMenuPage)
            currentDebugMenuPage = 7;
    }
    if (g_inputBuffer[3].pressedPriority & 0x800U)
        currentDebugMenuPage = 0;
}
#elif SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
void SUPP_Callback(void *parameter) {
    SetDebugScreenTextPosition(2, 2);
    switch (currentDebugMenuPage) {
    case 1:
        shenmue_s2_event_DebugLogToScreen("[ STEP ]\n\n");
        DisplayStepInfo();
        break;
    case 2: {
        shenmue_s2_event_DebugLogToScreen("[ TIME ]\n\n");
        std::int32_t step = 1;
        if (g_inputBuffer[3].held & 0x400U)
            step = 2;
        if (g_inputBuffer[3].held & 0x200U)
            step *= 4;
        if (static_cast<std::int16_t>(g_inputBuffer[3].held) < 0) {
            shenAdjustCurrentTimeByMinutes(static_cast<std::int16_t>(step));
            shenmue_s2_event_DebugLogToScreen("+%d minute", static_cast<int>(step));
        }
        if (g_inputBuffer[3].held & 0x4000U) {
            shenAdjustCurrentTimeByMinutes(static_cast<std::int16_t>(-step));
            shenmue_s2_event_DebugLogToScreen("-%d minute", static_cast<int>(step));
        }
        if (g_inputBuffer[3].held & 2U) {
            shenSetTimeSimulationTo(0);
            shenmue_s2_event_DebugLogToScreen("time stop");
        }
        if (g_inputBuffer[3].held & 4U) {
            shenSetTimeSimulationTo(1);
            shenmue_s2_event_DebugLogToScreen("time move");
        }
        break;
    }
    case 4:
        shenmue_s2_event_DebugLogToScreen("[ FLAG ]\n");
        DisplayFlagInfo(static_cast<SupportTaskData *>(parameter));
        break;
    case 3:
        shenmue_s2_event_DebugLogToScreen("[ EVENT ]\n");
        AssignEventPrintPointers();
        break;
    case 5: {
        shenmue_s2_event_DebugLogToScreen("[ STEP ]\n");
        std::int32_t step = static_cast<std::int32_t>(GetCurrentStep());
        if ((g_inputBuffer[3].repeatedPresses & 0x1000U) && step <= 2999999)
            step += 10000;
        if ((g_inputBuffer[3].repeatedPresses & 0x2000U) && step > 9999)
            step -= 10000;
        if (static_cast<std::int16_t>(g_inputBuffer[3].repeatedPresses) < 0 && step <= 2999999)
            step += 100;
        if ((g_inputBuffer[3].repeatedPresses & 0x4000U) && step > 99)
            step -= 100;
        if ((g_inputBuffer[3].repeatedPresses & 4U) && step <= 2999999)
            ++step;
        if ((g_inputBuffer[3].repeatedPresses & 2U) && step > 0)
            --step;
        SetSTEP(step);
        break;
    }
    case 6:
        if (IsSaveAllowed())
            return;
        shenmue_s2_event_DebugLogToScreen("[ SAVE ]\n\nPRESS A BUTTON\n");
        if (g_inputBuffer[3].pressedPriority & 0x400U)
            StartShowScreenOfId(1);
        break;
    case 7:
        shenmue_s2_event_DebugLogToScreen("[ SYSTEM METRICS ]\n\n");
        DisplaySystemMetrics();
        break;
    }
    if (!currentDebugMenuPage) {
        if (g_inputBuffer[3].pressedPriority & 0x800U)
            currentDebugMenuPage = 1;
        return;
    }
    if (DebugMenuInputBlockedNullsub())
        return;
    if (g_inputBuffer[3].pressedPriority & 0x80U) {
        currentDebugMenuPage = static_cast<std::int32_t>(static_cast<std::uint32_t>(currentDebugMenuPage) + 1U);
        if (static_cast<std::uint32_t>(currentDebugMenuPage) > 7U)
            currentDebugMenuPage = 1;
    }
    if (g_inputBuffer[3].pressedPriority & 0x40U) {
        currentDebugMenuPage = static_cast<std::int32_t>(static_cast<std::uint32_t>(currentDebugMenuPage) - 1U);
        if (!currentDebugMenuPage)
            currentDebugMenuPage = 7;
    }
    if (g_inputBuffer[3].pressedPriority & 0x800U)
        currentDebugMenuPage = 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t GetDebugMenuPage() {
    return currentDebugMenuPage;
}

// @verified - d
std::int32_t SetDebugMenuPage(std::int32_t page) {
    const std::int32_t previous = currentDebugMenuPage;
    currentDebugMenuPage = page;
    return previous;
}
#endif

// @verified - d
void ResetGameSysActivity() {
    gameSysActivityFlags = 0;
    for (std::int32_t index = 0; index < 4; ++index)
        gameSysActivityCounters[index] = 0;
}

// @verified - d
void SetGameSysActivityFlag(std::int32_t index) {
    gameSysActivityFlags |= 1 << index;
}

// @verified - d
void ClearGameSysActivityFlag(std::int32_t index) {
    gameSysActivityFlags &= ~(1 << index);
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t GetGameSysActivityFlag(std::int32_t index) {
    return gameSysActivityFlags & (1 << index);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SetScenarioTransientState(std::int32_t index, std::int32_t value) {
    if (index < 5)
        gameSysActivityCounters[index] = value;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t GetScenarioTransientState(std::int32_t index) {
    if (index < 5)
        return gameSysActivityCounters[index];
    return 0;
}
#endif

// @verified - d
std::int32_t GetScenarioFlagNotificationShown() {
    return g_scenarioFlagNotificationShown;
}

// @verified - d
void UpdateGameSysActivity() {
    if (g_inputBuffer[0].held & 0xf000U)
        SetGameSysActivityFlag(0);
    else
        ClearGameSysActivityFlag(0);
    if (g_inputBuffer[0].held & 0x40U)
        SetGameSysActivityFlag(1);
    else
        ClearGameSysActivityFlag(1);
    if (g_inputBuffer[0].held & 0x80U)
        SetGameSysActivityFlag(2);
    else
        ClearGameSysActivityFlag(2);
    if (static_cast<std::uint8_t>(g_inputBuffer[0].leftStickX - 126) > 4 || g_inputBuffer[0].leftStickY <= 125 || g_inputBuffer[0].leftStickY > 130)
        SetGameSysActivityFlag(3);
    else
        ClearGameSysActivityFlag(3);
    if (camCtrlIsConversationActive())
        SetGameSysActivityFlag(4);
    else
        ClearGameSysActivityFlag(4);
    if (GetParentMenu() && !UpdateSelectorMemo() && gameSysActivityFlags) {
        gameSysActivityCounters[0] = static_cast<std::int32_t>(static_cast<std::uint32_t>(gameSysActivityCounters[0]) - 1U);
        gameSysActivityCounters[1] = static_cast<std::int32_t>(static_cast<std::uint32_t>(gameSysActivityCounters[1]) - 1U);
        gameSysActivityCounters[2] = static_cast<std::int32_t>(static_cast<std::uint32_t>(gameSysActivityCounters[2]) - 1U);
        gameSysActivityCounters[3] = static_cast<std::int32_t>(static_cast<std::uint32_t>(gameSysActivityCounters[3]) - 1U);
        gameSysActivityCounters[4] = static_cast<std::int32_t>(static_cast<std::uint32_t>(gameSysActivityCounters[4]) + 1U);
    }
}

// @verified - d
void InitializeGameInputSuppression() {
    inputSuppressionFrames = 0;
}

// @verified - d
void UpdateGameInputSuppression() {
    inputSuppressionFrames = static_cast<std::int32_t>(static_cast<std::uint32_t>(inputSuppressionFrames) - 1U);
    if (inputSuppressionFrames < 0)
        inputSuppressionFrames = 0;
    else {
        LegacyInputSlot &input = g_inputBuffer[0];
        input.held = 0;
        input.previousHeld = 0;
        input.pressedPriority = 0;
        input.rawPressed = 0;
        input.repeatedPresses = 0;
        input.triggers[0] = 0;
        input.triggers[1] = 0;
        input.leftStickX = 0x80;
        input.leftStickY = 0x80;
    }
}

// @verified - d
void SuppressGameInput(std::int32_t frames) {
    if (frames < 31)
        inputSuppressionFrames = frames;
}

#if defined(SHENMUE_TARGET_S2_DC_EU)
void ResetPalPresentationOverride();
std::int32_t GetVideoMode();
#endif

// @verified - d
void GameSys(void *) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
    ResetPalPresentationOverride();
    if (GetVideoMode() == 80 && g_renderCallbackState != 1)
        return;
#endif
    g_currentShenmue1SaveAreaId = GetShenmue1SaveAreaId(g_currentMap);
    ResetGameSysActivity();
#if SHENMUE_IS_DC && SHENMUE_IS_S2
    supportIptMaximum = 0;
    supportIptMinimum = 0x00ffffffU;
#else
    gameSysUnusedState = 0;
    gameSysUnusedColour = 0x00ffffffU;
#endif
    g_worldDrawingEnabled = 1;
    InitializeGameInputSuppression();
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM || defined(SHENMUE_TARGET_S2_DC_US)
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(SUPP_Callback, 15, 2, 8, TASK_SUPP);
    std::int32_t *const support = static_cast<std::int32_t *>(HLib::GetTaskParameter(task));
    currentDebugMenuPage = 0;
    support[0] = 0;
    support[1] = -1;
    HLib::SetupTimedTask(task, 5);
#endif
    ResetSceneArchiveFileHandles();
    InitSceneEffects();
    MapControlTask_Enqueue(2);
    Queue_KeyRepeat(0);
    Queue_KeyRepeat(3);
    InitializeFrameVars();
    HLib::SetCurrentTaskTo(GameSys_Callback);
}

void GameSysNullsub() {
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void AssignMapFacialClip(shen_name speaker, const std::int16_t *clip) {
    const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    scenAssignFacialClip(control->scenarioTask, clip, speaker);
}

#endif

#undef SCENARIO_AUTHOR_CONTROL_ACTIVE

} // namespace s2
} // namespace shenmue


#endif
