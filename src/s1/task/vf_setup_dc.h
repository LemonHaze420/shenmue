#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_VF_SETUP_DC_HPP)
#define SHENMUE_S1_TASK_VF_SETUP_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/vfma_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
struct VFContactVolumeRecord {
    Vector3 offset;
    float radius;
    uint8_t node;
    uint8_t retained11;
    uint16_t mask;
};

extern const VFContactVolumeRecord kVFRootContactVolume;
float vfAccumEnemyGroundOffsetAndMask(const Vector3 *position, uint32_t *nearbyEnemies);
struct VFQuadrantEdge {
    float x0, y0, x1, y1;
};

struct VFAreaMask {
    uint8_t active;
    uint8_t shapeMode;
    uint8_t groundEffectVariant;
    SHEN_BYTE retained03[5];
    Vector2 vertices[4];
    uint32_t retained28[2];
#if defined(SHENMUE_S1_SHC)
    uint32_t quadrantMask[2];
#else
    uint32_t quadrantMaskLow;
    uint32_t quadrantMaskHigh;
#endif
    int8_t neighbors[4];
    uint32_t retained3c;
};
struct VFAnchor {
    uint8_t enabled;
    uint8_t excludeFromSelection;
    SHEN_BYTE retained02[2];
    Vector3 position;
};
struct VFFormationGroup {
    Character *character;
    Character *blockedBy;
    VFEnemySlot *slot;
    uint16_t hpCurrent;
    uint16_t hpTotal;
    uint8_t fightStyle;
    int8_t hpPoolMode;
    uint8_t teamId;
    uint8_t state;
    uint32_t waveFlags;
    uint32_t selectFlags;
    uint32_t actorFlags;
    int8_t hpRegenRate;
    int8_t hpRegenOffset;
    int16_t soundHpFloor;
    uint16_t groupHpFloor;
    uint16_t requiredFighterRank;
    int16_t fighterRankMin;
    int16_t fighterRankMax;
    int16_t activeTriggerFrames;
    int16_t idleTriggerFrames;
    uint16_t animationId;
    int16_t spawnYaw;
    Vector3 spawnPosition;
    uint8_t contactType;
    uint8_t scriptParameter;
    int8_t stageObjectIndex;
    uint8_t pairedSlotIndex;
    int8_t startType;
    SHEN_BYTE retained45[3];
};





bool vfBindEnemySlotToFormationEntry_s1(VFEnemySlot *slot);
void vfSaveEnemySlotConfig(VFEnemySlot *slot);
void vfApplyEnemySlotConfigToCharaAndMot(VFEnemySlot *slot);
void vfDetachContactSlot(VFMAData *game, VFEnemySlot *slot);
bool vfTransitionEnemySlotToInactive_s1(VFMAData *game, VFEnemySlot *slot);
uint8_t vfFindCharacterSlot(VFMAData *game, Character *character);
FightingMotionWork *vfAllocateActor();
VFSlotRuntimeState *vfAllocateSlotRuntime();
uint32_t vfRegisterContactSlot_s1(VFMAData *game, VFEnemySlot *slot);
bool vfRestoreInactiveFormation(VFMAData *game, VFEnemySlot *slot);
void vfclResolveContactPoseConstraints(MotionInformationWork *motion, void *user);
int8_t vfStageResolveQuadrantForPointXZ(float x, float z, uint8_t quadrant);
void vfUpdateDefaultReactionAnim_s1(VFEnemySlot *slot, uint16_t animation);
void vfmaAssignHmdlReferences(VFMAData *game, VFEnemySlot *slot);
void vfSelectDefaultReactionAndGuardAnims_FightingMotionWork(FightingMotionWork *actor);
void vfUpdateGuardLevel_s1(VFMAData *game, uint8_t index);
uint8_t vfPickOpponentSlotByPriority(VFMAData *game, uint8_t maximumPriority);
bool vfEnemySlotResetAndRestartCycle_s1(VFMAData *game, VFEnemySlot *slot);
bool vfActivateFormation(VFMAData *game, VFFormationGroup *formation);
void vfResetActorReactionStateForContact_s1(VFMAData *game, uint8_t index);
void vfAssignNearestOpponents_s1(VFMAData *game);
bool vfActivateCharacter(Character *character);
void FREE_70MB();
uint32_t EnqueueVFGI(uint8_t startSlot, uint8_t maximumEnemies, float knockbackAmount, uint8_t battleType, uint32_t guardEffectSeconds);
struct VFFightEffectFade {
    int16_t instance;
    uint16_t frames;
    float opacity;
};
extern VFFightEffectFade g_vfFightEffectFades[5];
extern int32_t g_vfFightGroundTaskSlots[5];
extern uint8_t g_vfFightGroundEffectCount;
extern int32_t g_vfGaugeTextures[8];
extern PackModel *g_vfBattlePlayerModel;
extern Mt5Object *g_vfBattlePlayerHierarchy;
extern Mt5Object *g_vfSavedPlayerHierarchy;
extern int32_t g_vfPlayerModelRestoreState;
extern uint16_t g_vfRunButtonId;
extern uint16_t g_vfConfirmButtonMask;
extern uint8_t g_vfMoveAnimTypeLut[3][20];
float shenCheckIntersectionWithOffset(Character *character, Vector3 *position);

#if defined(SHENMUE_S1_SHC)
uint32_t shenStartFGST(uint32_t unused, uint8_t enemies, uint8_t groups, int8_t areaMasks, uint8_t anchors);
#else
uint32_t shenStartFGST(uint8_t enemies, uint8_t groups, int8_t areaMasks, uint8_t anchors);
#endif
void vfAllocateEnemySlots(uint8_t count);
void vfAllocateFormationGroups(uint8_t count);
void vfAllocateAreaMasks(int8_t count);
void vfAllocateAnchors(uint8_t count);
void vfLoadBattle70Pack();
Mt5Object *PAKF_CloneModel(PackModel *model);
#endif
struct VFStageSetupParameters {
    uint32_t command;
    uint32_t blockedCharacter;
    int32_t hpPoolMode;
    uint32_t team;
    uint32_t hp;
    uint32_t style;
    int32_t animation;
    int32_t yaw;
    Vector3 position;
};

extern uint8_t g_vfAnchorCount;
extern uint8_t g_vfEnemySlotCount;
extern uint8_t g_vfFormationCountByTeam[2];
extern uint8_t g_vfPlayerFormationIndex;
extern uint32_t g_vfStageControlFlags;
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
SHEN_INLINE SHEN_CONSTEXPR const char *kVfStyleNames[] = {"RYOU", "ZAKO1", "ZAKO2", "ZAKO3", "ZAKO4", "BUKA", "CHAI", "ZAKO5", "NURAL", "TOGYU", "CHIN",
    "CHOYU", "FUKU", "SYUEI", "REN", "KENMN", "HOGAN", "KEIKA", "TERRY", "MBOS1", "KISYO", "DEKU", "TONY", "JONES", "DICK", "HARRY", "SMITH", "CHAI2", "KISY2",
    "KISY3", "MRSK", "GORO", "HTNK"};
#endif
void vfInitializeStage();
void vfInitializeFightEffects();
void vfLoadFighterStyle(uint8_t style);
uint32_t vfStageSetupUtil(uintptr_t command, Character *blockedBy, int8_t hpPoolMode, uint8_t team, uint16_t hp, uint8_t style, int16_t animation, int16_t yaw,
    float x, float y, float z);
uint32_t vfConfigureFormationGroup(Character *character, int8_t mode, uint32_t flags, uint32_t value);
bool vfTransitionToInactive(Character *character);
void VFMA_ToggleBattleState(int8_t mode);
void vfSetRingBoundary(const Vector3 *position, float radius);
uint32_t vfSetAreaMask(uint8_t index, const VFAreaMask *source);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
struct VFGW {
    float field0;
    float field4;
    float field8;
    int16_t hp;
    int16_t sweepPos;
    int16_t sweepPhaseReset;
    int16_t sweepPhase;
    int16_t sweepPhaseStep;
    int16_t sweepDir;
    int16_t field18;
    int16_t sweepPosMax;
    int16_t sweepPosMin;
    uint8_t sweepActive;
    uint8_t pad1f;
    uint8_t field20;
    uint8_t field21;
    uint8_t field22;
    uint8_t field23;
    int16_t pulsePos;
    int16_t pulseAmpBase;
    int16_t pulseStep;
    int16_t pulseAmp;
    int16_t pulseDir;
    int16_t pulsePosMax;
    int16_t pulsePosMin;
    uint8_t pulseLocked;
};





extern VFGW *g_pVFGW_Widget;
extern int32_t g_70mbLastRankIndex;
extern uint32_t g_70mbLastTimeTicks;
void InitVFGW_s1();
void vfReleaseGauge();
void vfgwUpdateGauge_FightingMotionWork(FightingMotionWork *actor);
void vfUpdateBattleCamTargets(VFMAData *game);
void vfQueueVoiceReaction_VFMADataPtr(VFMAData *game);
void MFBT_DrawElapsedTime(uint32_t ticks);
int32_t MFBT_InsertTime(uint32_t ticks);
void MFBT_DrawRankResult();
void MFBT_DrawResult();
void MFBT_DrawFightResultTransition(void *);

#endif

#endif
