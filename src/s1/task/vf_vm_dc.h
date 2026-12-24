#pragma once
#include "s1/task/vfma_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

extern uint8_t g_vfStagePathScratch[2][128];
extern uint32_t g_vfTerrainProbeResult;
extern uint16_t g_vfFrameEventTime;
extern const char kVfAmbientVoices[5][12];
bool vfHasSkillFlags(uint32_t flags);
int32_t vfGetBattleSoundMode();
void vfMarkStageObjectHit(FightingMotionWorkPrefix *actor);
void vfThrowHitStageObject(FightingMotionWorkPrefix *actor);
void vfBeginKnockbackRootMotion(FightingMotionWorkPrefix *actor);
MotionNodeRuntime *vfFindMotionNode(int32_t nodeId, MotionNodeRuntime *nodes);
float vfGetTerrainContactRadius();
int32_t vfFramesUntilKnockbackHeight(FightingMotionWorkPrefix *actor, float threshold);
bool vfPushCurrentMatrix();

#endif
