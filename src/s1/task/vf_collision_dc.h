#pragma once
#include "s1/task/vfma_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO


static const shen_name kVfSpecialContactFighter = SHEN_NAME4('T', 'O', 'G', 'M');
static const uint32_t kVfCollisionProbeCount = 19;
extern const VFContactVolumeRecord kVfContactVolumes[20];
extern const VFContactVolumeRecord kVfSpecialContactVolumes[20];
extern const Vector3 kVfContactRootOffset;
extern const VFContactVolumeRecord kVfTerrainContactVolume;
extern int32_t g_vfContactReactionCode;
void VFCL_ApplyImpact(FightingMotionWorkPrefix *attacker, FightingMotionWorkPrefix *defender) ;
void GetTransformAndTransformVector3(FightingMotionWorkPrefix *actor);
void VFCL_ResetContactProfile(FightingMotionWorkPrefix *actor);
uint8_t VFCL_PairIsInRange(VFCLTaskDataPrefix *context, uint8_t first, uint8_t second);
void VFCL_ResolvePush(VFCLTaskDataPrefix *context, uint8_t first, uint8_t second) ;
void VFCL_ResolveAttack(VFCLTaskDataPrefix *context, uint8_t first, uint8_t second) ;
void vfSelectContactReaction(FightingMotionWorkPrefix *target, FightingMotionWorkPrefix *source, int32_t mode)
    ;
void VFCL_TraceActorTerrain(VFCLTaskDataPrefix *context, uint8_t index) ;
void VFCL_ResolveTerrain(VFCLTaskDataPrefix *context) ;
void VFCL_ResolvePairedDrift(VFCLTaskDataPrefix *context) ;
void VFCL_UpdateActorTerrain(FightingMotionWorkPrefix *actor) ;
 void VFCL_MoveActorContact(FightingMotionWorkPrefix *actor, float x, float z) ;

MotionNodeRuntime *VFCL_GetCachedMotionNodes(MotionInformationPrefix *motion) ;
float VFCL_SweptProbeDistance(FightingMotionWorkPrefix *first, FightingMotionWorkPrefix *second, uint8_t a, uint8_t b)
    ;
void VFCL_OffsetCachedNodeTransforms(FightingMotionWorkPrefix *actor, float x, float z);
void VFCL_UpdateEnemyCollisionCache();
void vfUpdateStageObjects(VFMADataPrefix *game);

#endif
