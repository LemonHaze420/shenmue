#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_RIGS_DC_HPP)
#define SHENMUE_S1_MOTION_RIGS_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct MotionRigNodeSource {
    int8_t nodeId;
    uint8_t templateParentOrMode;
    uint8_t flipFlags;
    uint8_t flags;
    uint8_t hasBindTranslation;
    int8_t childCount;
    int8_t pairedNode;
    uint8_t kind;
    Vector3 position;
    Vector3i rotation;
    const int8_t *children;
};

struct MotionRigData {
    const uint8_t *nodeCount;
    const MotionRigNodeSource *nodes;
    void (*applyPose)(MotionNodeRuntime *);
};

void MOTN_ApplyAkiraRig(MotionNodeRuntime *nodes);
void MOTN_ApplyTogBigRig(MotionNodeRuntime *nodes);
void MOTN_ApplyChaRig(MotionNodeRuntime *nodes);
void MOTN_ApplyDebRig(MotionNodeRuntime *nodes);
void MOTN_ApplyGakKkoRig(MotionNodeRuntime *nodes);
void MOTN_ApplyGenRig(MotionNodeRuntime *nodes);
void MOTN_ApplyOtherHumanStandardRig(MotionNodeRuntime *nodes);
void MOTN_ApplyJijRig(MotionNodeRuntime *nodes);
void MOTN_ApplyKodRig(MotionNodeRuntime *nodes);
void MOTN_ApplyOtherHumanScript09Rig(MotionNodeRuntime *nodes);
void MOTN_ApplyOtherHumanRig(MotionNodeRuntime *nodes);
void MOTN_ApplyOtherHumanScript11Rig(MotionNodeRuntime *nodes);
void MOTN_ApplySypRig(MotionNodeRuntime *nodes);
void MOTN_ApplyAkiraVariantRig(MotionNodeRuntime *nodes);
void MOTN_ApplySypScriptRig(MotionNodeRuntime *nodes);
void MOTN_ApplySinRig(MotionNodeRuntime *nodes);
void MOTN_ApplyCatRig(MotionNodeRuntime *nodes);
void MOTN_ApplyYagRig(MotionNodeRuntime *nodes);
void MOTN_ApplyDogRig(MotionNodeRuntime *nodes);
void MOTN_ApplyPnwRig(MotionNodeRuntime *nodes);
void MOTN_ApplyKittenRig(MotionNodeRuntime *nodes);
#if defined(SHENMUE_S1_SHC) && defined(MOTN_UNSIZED_RIG_TABLE)

extern const MotionRigData kMotionRigData[];
#else
extern const MotionRigData kMotionRigData[21];
#endif
const MotionRigNodeSource *MOTN_FindRigNode(int32_t nodeId, uint32_t rig);

#endif

#endif
