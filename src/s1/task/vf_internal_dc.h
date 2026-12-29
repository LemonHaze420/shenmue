#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_VF_INTERNAL_HPP)
#define SHENMUE_S1_TASK_VF_INTERNAL_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/vfma_base_dc.h"
#include "s1/task/vf_setup_dc.h"
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/task/vfcl_dc.h"
#include "s1/task/vf_core_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/input_dc.h"
#include "s1/motion_dc.h"
#include "s1/collision_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/player_control_dc.h"
#include "s1/lighting_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/task/sygh_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/boot_dc.h"
#include "platform/dc/sdk_dc.h"
#else
#include "s1/task/scen/scen_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/input_dc.h"
#include "s1/motion_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/mt5_types_dc.h"
#include "s1/boot_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/task/time_dc.h"
#include "s1/collision_dc.h"
#include "s1/player_control_dc.h"
#include "s1/frame_pipeline.h"
#include "s1/lighting_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/btpk_dc.h"
#include "s1/task/came.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/effe.h"
#include "s1/task/char_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/vfcl_dc.h"
#include "s1/task/vf_core_dc.h"
#include "s1/task/sygh_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/wzog.h"
#include "s1/task/tmex_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/task/vf_stage_utils_dc.h"

#endif
#include "s1/task/vf_fighting_style_base_dc.h"
#include <mathf.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    kSfxEventPending = 0x00000001U,
    kPlayerAssist = 0x00010000U,
    kHpTeamBased = 0x00020000U,
    kHpPeriodicDamage = 0x00040000U,
    kWaveBased = 0x00080000U
};

extern VFFightStage *g_pFightStage;

typedef uint32_t VFActionBitsType;
SHEN_INLINE VFActionBitsType vfActionBits(SHEN_CREF(VFActionStorage) action) {
    return *((const VFActionBitsType *)(&action));
}
SHEN_INLINE VFActionStorage vfMakeAction(uint32_t word) {
    VFActionBitsType bits = ((VFActionBitsType)(((int32_t)(word))));
    return *((VFActionStorage *)(&bits));
}

#define kActorToken ((uint32_t)(SHEN_NAME4('F', 'G', 'T', 'M')))
#define kSlotToken ((uint32_t)(SHEN_NAME4('F', 'E', 'N', 'E')))
enum { kNativeActorAllocationSize = 0xb08 };
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#else
extern uint8_t g_vfMoveAnimTypeLut[3][20];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
Vector3 GetPositionForEntity(const CharacterNode *node);
Vector3i GetEulerAnglesForEntity(SHEN_CREF(CharacterNode) node);
void shenApplyTranslationToAll(CharacterNode *node, const Vector3 *position);
const uint8_t *shenLookupAnimationIndex(uint16_t animation, uint8_t kind);
FightPoseWork *FIGP_GetWork(Character *character);
SHEN_INLINE const SHEN_BYTE *MOTN_GetReactionDataForAnimId(uint16_t animation) {
    return MOTN_FindAnimationExtraRecord(animation, 0x40);
}
#else
struct VFContactVolumeRecord {
    Vector3 offset;
    float radius;
    uint8_t node;
    uint8_t reserved;
    uint16_t mask;
};
#endif
extern const SHEN_ARRAY(VFContactVolumeRecord, 10, kVFContactVolumes);

enum VFState SHEN_ENUM_BASE(int32_t) {
    VFS_Init = 0,
    VFS_AttachAndFlag = 1,
    VFS_SetupParticipants = 2,
    VFS_InBattle = 3,
    VFS_EvaluateResult = 4,
    VFS_ResultTimeline = 5,
    VFS_PostResultSetup = 6,
    VFS_WaitSettle = 7,
    VFS_PostBattleDelay = 8,
    VFS_WaitRetryDialog = 9,
    VFS_Teardown = 10
};

enum VFSlotState SHEN_ENUM_BASE(uint8_t) { SS_Allocated = 0, SS_Ready = 1, SS_Active = 2, SS_Cooldown = 3, SS_Inactive = 4 };

enum VFBattleFlags SHEN_ENUM_BASE(uint32_t) {
    PlayerAggro = 0x1,
    FreeBattleExitPrompt = 0x2,
    EnemyAggro = 0x4,
    FreeBattleIntroActive = 0x8,
    FreeBattleExitActive = 0x10,
    BattleCamUiLock = 0x20,
    PadInputOverride = 0x40,
    ExitConfirmPending = 0x80,
    SequenceCooldown = 0x100,
    DisableRankUpdate = 0x200
};
#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern VOBJ *g_pVOBJ[8];
#define g_vfStageObjs g_vfStageObjectsByIndex
#define g_vfObjectRoot g_vfStageObjects
#else
extern SHEN_ARRAY(VOBJ *, 8, g_pVOBJ);

extern SHEN_ARRAY(VFStageObject *, 20, g_vfStageObjs);

extern VFStageObject *g_vfObjectRoot;
#endif

extern VFMAData *g_pFightMain;

extern int32_t g_vfShouldLoad70mbAssets;

extern float g_maxDist;

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#else
extern uint16_t g_vfConfirmButtonMask;
#endif

extern uint8_t g_fgenNumAnchors;

extern uint8_t g_frmgFormationIndex;

extern SHEN_ARRAY(VFRegistryEntry, 16, g_vfFightRegistry);

extern Character *const kVFFormationSpawnCharacter;

const uint32_t *Words(void *params);

void SetResult(ScenarioContext *context, uint32_t value);

void SetResult_float(ScenarioContext *context, float value);


Character *FindCharacter(ScenarioContext *context, uint32_t id);

void AllocateFCMG(uint8_t count);

void AllocateFRMG(uint8_t count);

void AllocateFCEL(int8_t count);

void AllocateFGEN(uint8_t count);

void vfSelectDefaultReactionAndGuardAnims(VFActor *actor);

void vfRegisterAnimSetMoveUsage(uint8_t fighterId);

void vfUnlockFreeBattleMove(VFMAData *game, uint8_t fighterId);

const SHEN_BYTE *FindDynaEntry(uint32_t id);

uint16_t ReadPackedU16(const void *value);

void UpdateRepeatedReactionHistory(VFActor *actor);

bool ApplyPendingHitReactionMotion(VFActor *actor, bool guardRealignYaw);

uint16_t NextVFFrameEventRandomWord();

void vfHandleImpactSfxAndDefeat(VFActor *self, int16_t damage, uint8_t attackerSelectMode);

void ResetStageObjectMotion(VFStageObject *object);

void vfStageObjectApplyVelocity(VFActor *actor);

void vfStageObjectResetAndActivateForChara(int32_t index, Character *character);

int32_t vfPredictKnockbackFramesToZ(const VFActor *actor, float targetY);

void vfSetPairedFighter(VFMAData *game, uint8_t selfId, uint8_t pairedFighterId);

void vfUpdatePairActionState(VFActor *self, const VFActor *other);

void vfUpdatePairedFighterState(VFActor *self, VFActor *pairedFighter);

void vfPreUpdateAction(VFActor *actor);

void vfDispatchQueuedReactionEvent(VFActor *actor);

void vfSelectHitReactionSequence(VFActor *actor, uint8_t index);

void UpdateVFQueuedActionLifecycle(VFActor *actor);

void vfclUpdatePairingFacing(VFActor *actor);

void UpdateVFKnockbackPhysics(VFActor *actor);

void UpdateVFAutoAdvanceLanding(VFActor *actor);

void vfUpdateMotionTargetPointAndParams(VFActor *actor);

void vfUpdateAnimFlagsAndEvents(VFActor *actor);

void vfUpdateAirborneAnimationTiming(VFActor *actor);

bool vfAssignVoiceFor(VFMAData *game, uint8_t voiceCode);

bool vfmaAssignVoiceReactForFrame(VFMAData *game, uint8_t voiceCode);

extern const SHEN_ARRAY(uint16_t, 8, g_vfCameraSectors);

extern const SHEN_ARRAY(uint16_t, 16, g_vfCameraYawAngles);

uint8_t vfAdvanceAICommand(VFActor *actor);
int32_t VFReactionCameraYaw();

bool vfStageCheckPointInQuadrantXZ(float x, float z, int8_t quadrant);

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#else
int8_t vfStageResolveQuadrantForPointXZ(float x, float z, uint8_t quadrant);
#endif

struct VFAIProfileBE {
    uint8_t command_table_offset_be[4];
    uint8_t assist_window_base_fx16_be[4];
    uint8_t reserved08[4];
    uint8_t assist_angle_limit_be[2];
    uint8_t unk_0e_be[2];
    uint8_t special_timer_init_be[2];
    uint8_t phase_arg_init;
    uint8_t base_guard_level;
    uint8_t command_count;
    uint8_t style_flags;
    uint8_t hp_phase_cfg[14];
    uint8_t command_pool_24[3][8];
    uint8_t command_pool_3c[3][8];
    uint8_t phase_select_pool_54[4];
    uint8_t phase_select_pool_58[4];
    uint8_t phase_select_pool_5c[4];
    uint8_t phase_select_pool_60[2];
    uint8_t phase_select_pool_62[2];
    uint8_t reserved_64_69[6];
    uint8_t phase_select_pool_6a[4];
    uint8_t phase_select_pool_6e;
    uint8_t reserved_6f_72[4];
    uint8_t react_state02_end_pool_near[2];
    uint8_t react_state02_end_pool_far[2];
    uint8_t reaction_prog_header_77_7b[5];
    uint8_t reaction_prog_preset_blob[338];
};
#if defined(SHENMUE_S1_SHC)
void vfResetFightSound(VFMAData *game);
#define vfResetSfxTimers vfResetFightSound
#else
void vfResetSfxTimers(VFMAData *game);
#endif

typedef int8_t (*VFAISelector)(VFActor *, VFSlotRuntimeState *);
typedef uint8_t (*VFMainCallback)(VFActor *, VFSlotRuntimeState *);
struct VFAIBehaviour {
    VFAISelector select;
    VFMainCallback publish;
};
extern const VFAIBehaviour kVFAIBehaviours[58];

enum SHEN_ENUM_CLASS VFCollisionCounterEvent SHEN_ENUM_BASE(uint8_t) { ContactRegistered, HitConfirmed, HitSequenceEnded };
void vfmaUpdateCollisionCounter(VFMAData *game, VFCollisionCounterEvent event, uint16_t fighterId);

VFStateMachineResult RunReactionStateMachine(VFActor *actor);


float VF_GetLocalActorAnimScale(const VFActor *actor);

void vfSetupAreaMaskTable();

enum { kVFMirrorReactionAngle = 0x40U };
uint16_t vfAccumulatedYaw(Character *character);

void vfUpdateDefaultReactionAnim(VFEnemySlot *group, uint16_t animationId);

bool vfBindEnemySlotToFormationEntry(VFEnemySlot *group);

bool vfTransitionEnemySlotToInactive(VFMAData *game, VFEnemySlot *group);

void vfApplyEnemySlotAxisOffsetDecay(int8_t releasedSlot);

float vfAccumEnemyGroundOffsetAndMask_int32_t(SHEN_CREF(Vector3) position, int32_t *nearbyEnemies);

uint8_t vfStageFindQuadrantForPointXZ(float x, float z);

bool vfAttachCharaToFormationSlot(VFMAData *game, VFEnemySlot *group);

bool vfEnemySlotResetAndRestartCycle(VFMAData *game, VFEnemySlot *group);

bool vfTransitionEnemySlotToCooldown(VFMAData *game, VFEnemySlot *group);

void vfmaRecycleDefeatedEnemySlots(VFMAData *game);

void vfUpdateRenderOpacityForAll(VFMAData *game);

uint8_t vfPickOpponentSlotByPrioRank(VFMAData *game, uint8_t rank);

uint8_t vfRegisterContactSlot(VFMAData *game, VFEnemySlot *group);

MotionNodeRuntime *vfFindEffectorRow(void *rows, uint8_t nodeId);

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#else
void vfclResolveContactPoseConstraints(MotionInformationWork *motion, void *user);
#endif

void vfUpdateContactEffectorHeightConstraints_Callback(MotionInformationWork *motion, void *user);

void vfResetActorReactionStateForContact(VFMAData *game, uint8_t index);

void vfUpdateGuardLevel(VFMAData *game, uint8_t index);

void vfAssignNearestOpponents(VFMAData *game);

void vfHandleAggroStateChange(VFMAData *game, VFEnemySlot *group, VFFormationGroup *formation);

void vfUpdateEnemySlotFormationAndYaw(VFMAData *game);

bool vfRegisterFormationSlotForBattle(Character *character);

VFMAData *vfMainGetCurrent();

extern int32_t g_VFForcePlayerGodmode;

bool VFCL_CheckConnectionGraph(VFActor *attacker, VFActor *defender);

float VFCL_ResolveImpact(VFActor *attacker, VFActor *defender, float baseImpact);

void VFCL_PlayImmediateHitCue(float impact, const VFActor *attacker);

extern uint32_t g_vfHitActionContext;

void vfAssignJumpIfNeeded(const VFActor *attacker, const VFActor *defender);

uint16_t VFCL_SelectReactionAnimation(VFActor *attacker, const VFActor *defender, uint32_t selector);

void VFCL_SetAction(VFActionStorage *action, uint16_t animation, uint8_t state);

bool VFCL_PublishSpecialCounter(VFActor *attacker, VFActor *defender);

void VFCL_ApplyImpact(VFActor *attacker, VFActor *defender);

void vfSetNearbyFighterXZ(VFEnemySlot *fighter, float x, float z);

void vfclMoveEntityWithContactHistory(VFActor *actor, float x, float z);

const uint8_t *StageObjectCollisionMask();

void vfFreeStageObjects();

struct VFKnockbackInfo {
    float baseScale;
    float reserved;
    float groundScale;
    float counterGroundScale;
    float fallScale;
    float counterFallScale;
    uint16_t groundAngle;
    uint16_t counterGroundAngle;
    uint16_t fallAngle;
    uint16_t counterFallAngle;
};

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_VF_HIT_OWNER)
SHEN_INLINE constexpr SHEN_ARRAY(VFKnockbackInfo, 5, kVFKnockbackInfo) = {SHEN_ARRAY_BEGIN{1.0f, 1.0f, 1.0f, 1.2f, 1.0f, 1.2f, 0x1000, 0x1700, 0x0c00, 0x1300},
    {1.0f, 1.0f, 1.5f, 1.8f, 1.2f, 1.44f, 0x1800, 0x1b00, 0x1200, 0x1900}, {1.0f, 1.0f, 2.0f, 2.1f, 1.2f, 1.44f, 0x1600, 0x1800, 0x1200, 0x1600},
    {1.0f, 1.0f, 2.5f, 2.5f, 2.5f, 2.5f, 0x1c00, 0x1c00, 0x1c00, 0x1c00}, {1.0f, 1.0f, 1.3f, 1.2f, 1.2f, 1.2f, 0x0900, 0x1700, 0x0800, 0x1300} SHEN_ARRAY_END};
#endif

extern int32_t g_vfBattleForceEndRequested;

extern uint8_t g_shenFightState;

extern uint8_t g_activeHpRegenProfile;

extern uint8_t g_shenFightState2;

extern uint32_t g_vfRuntimeAccumFightTicks;

extern int32_t g_vfAirborneAngle;

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#else
extern VFGW *g_pVFGW_Widget;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#else
extern int32_t g_70mbLastRankIndex;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#else
extern uint32_t g_70mbLastTimeTicks;
#endif

uint8_t shenInsertTimeIntoTop5AndGetRank(uint32_t ticks);

void vfmaAccumulatePlayerCombatStats(VFMAData *game);

void InitVFGW();

void vfgwUpdateGauge(VFActor *actor);

void vfInitReactTable(VFMAData *game);

void vfQueueVoiceReaction(VFMAData *game);


void vfUpdateWorldTransformAndFacingAngle(VFActor *actor);


void figpResolveAnimID(const VFMAData *game);

void vfInitAnimTypeLUT(const VFMAData *game);

void UpdateCurrentAssistWindow(VFActor *actor);

void UpdateSlotRuntimeMetricsAndTimers(VFActor *actor);

void vfApplyYawRecursive(VFActor *actor);

void UpdateScenarioHpPhaseConfig(VFActor *actor);

void vfUpdateHitFacingAndKnockback(VFActor *actor);

uint32_t vfUpdateContactSlotsAndGroundFlags(VFActor *self);

void vfUpdateMain(VFActor *actor);

void vfmaUpdateNextReaction(VFActor *actor);


void vfUpdateGroundHeightAndEnemyContacts(VFActor *actor);

void vfResolvePairInteraction(VFActor *self);

void vfUpdatePoseWithSfx(VFActor *actor);


uint8_t VF_GetAnimSetValue(uint8_t animSetIndex);

int32_t shenQueryFightTaskOrRegistryValue_vf_detail(Character *character);


void vfMonitorDrawMode(VFMAData *game);

void vfUpdateUI(VFMAData *game);

extern uint32_t g_70mbBestTimesTicks[5];

void vfclResolveHitVsHitOutcome_VFActor_VFActor(VFActor *actorA, VFActor *actorB);

extern uint8_t g_globalFlags[1];

extern uint32_t g_searchLockOnFlags;

extern int32_t g_searchAnyInputPressedLatched;

extern int32_t g_searchAPressedLatched;

extern Vector2i g_debugTextPosition;

extern int32_t g_characterDrawMode;

extern int32_t g_drawMode;

extern uint8_t g_disableClockAndActionSelector;

extern SHEN_ARRAY(uint8_t, 128, g_shenmueFlags);

void HLib_InertTaskCallback(TaskData *taskData);

#define kTaskDataToken ((uint32_t)(SHEN_NAME4('T', 'A', 'S', 'K')))

#define kVfmaToken ((uint32_t)(SHEN_NAME4('V', 'F', 'M', 'A')))

#define kFightName ((uint32_t)(SHEN_NAME4('F', 'G', 'H', 'T')))

#define kDynaToken ((uint32_t)(SHEN_NAME4('D', 'Y', 'N', 'A')))

enum { kRunOrDashMode = 0x400U };

#define kPtmvToken ((uint32_t)(SHEN_NAME4('P', 'T', 'M', 'V')))

enum { kEnemyCapacity = 16 };

enum { kFormationCapacity = 127 };

enum { kAreaMaskCapacity = 64 };

enum { kAnchorCapacity = 64 };

SHEN_INLINE constexpr float kVFFixedUnitsPerRadian = 65536.0f / 6.2831855f;

enum { kFightStyleCapacity = 64 };

enum { kVFAirborne = 0x4U };

enum { kVFNoContactPairing = 0x40000U };

enum { kVFLockMovementInput = 0x4000000U };

struct VFAggroReactionConfig {
    uint8_t enemyCountThreshold;
    uint16_t initialReactionId;
    uint16_t followupReactionId;
};

SHEN_INLINE constexpr SHEN_ARRAY(VFAggroReactionConfig, 3, g_vfAggroReactionConfig) = {
    SHEN_ARRAY_BEGIN{5, 0x0997, 0x09bd}, {31, 0x08f3, 0x095b}, {51, 0x09dc, 0x09dd} SHEN_ARRAY_END};

#endif
