#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_CONTACT_DC_HPP)
#define SHENMUE_S1_MOTION_CONTACT_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/cloth_model_dc.h"
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"

struct MotionContactTarget {
    Vector3 position;
    float radius;
    uint8_t type;
    SHEN_BYTE retained11[3];
};

struct MotionContactTargetList {
    SHEN_BYTE retained00[2];
    uint8_t count;
    SHEN_BYTE retained03[0x0d];
    MotionContactTarget *entries;
};
#endif

extern float g_motnContactRadiusBias;
extern MotionNodeRuntime *g_motnRightAnkleNode;
extern MotionNodeRuntime *g_motnLeftAnkleNode;
extern MotionNodeRuntime *g_motnRightAnkleSourceNode;
extern MotionNodeRuntime *g_motnLeftAnkleSourceNode;
extern Vector3 g_motnRightAnkleSampled;
extern Vector3 g_motnLeftAnkleSampled;
extern Vector3 g_motnRightAnkleSourceSampled;
extern Vector3 g_motnLeftAnkleSourceSampled;

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void MOTN_ApplyArmAimOffsetWithDamping(
    float radiusBias, MotionNodeRuntime *ankle, SHEN_CONST ClothCollisionSphere *sphere, Vector3 *current, Vector3 *damping, int32_t changed);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
extern Vector3 g_motnRightAnkleCubic;
extern Vector3 g_motnLeftAnkleCubic;
void MOTN_InterpolateCubicPosition(float amount, Vector3 *output, MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_ApplyArmAimOffsetWithDamping(
    float radiusBias, float amount, MotionNodeRuntime *ankle, SHEN_CONST MotionContactTarget *target, Vector3 *current, Vector3 *damping, int32_t changed);
#endif

void MOTN_ProjectToMaxDistance(float maximum, MotionNodeRuntime *ankle, MotionNodeRuntime *thigh);

#endif
