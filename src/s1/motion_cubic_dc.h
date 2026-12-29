#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_CUBIC_DC_HPP)
#define SHENMUE_S1_MOTION_CUBIC_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

struct MotionSequenceCurveKey {
    float time;
    float inSlope;
    float outSlope;
    float value;
};

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#include "s1/motion_keyframes_dc.h"

struct MotionCubicSequenceScratch {
    Vector3 startTangent[10];
    Vector3 endTangent[10];
    Vector3 startAnchor[5];
    Vector3 endAnchor[5];
};




extern float g_motnSequenceRootLift;
extern float g_motnSequenceLeadHandLift;
extern float g_motnSequenceTrailHandLift;
extern float g_motnSequenceActiveFrame;
extern float g_motnSequencePreviousFrame;
extern MotnKeyframeChannel g_motnSequenceLiftCurve;
extern int32_t g_motnCubicAngleDifference;
extern float g_motnCubicAngleSine;
extern const uint16_t kMotionSequenceLiftValues[15];
extern const uint8_t kMotionSequenceLiftFrames[5];
extern const uint8_t kMotionSequenceLiftTypes[2];
void MOTN_InitializeSequenceLiftCurve();
#if defined(SHENMUE_S1_SHC)
void MOTN_SetBranchInterpolation(MotionNodeRuntime *node, float amount);
#else
void MOTN_SetBranchInterpolation(float amount, MotionNodeRuntime *node);
#endif
#if defined(SHENMUE_S1_SHC)
int32_t MOTN_BlendRotateByAngle(Matrix4x4 *output, float amount, const Matrix4x4 *source, const Matrix4x4 *active);
#endif
int32_t MOTN_InterpolateTurnMatrices(float amount, Matrix4x4 *output, const Matrix4x4 *source, const Matrix4x4 *active);
void MOTN_BlendCubicNodeTranslationRotation(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active);
void MOTN_SolveCubicBoneHierarchy(float amount, MotionNodeRuntime *source, MotionNodeRuntime *active);
float MOTN_EvaluateCubicSegment(float time, const MotionSequenceCurveKey *first, const MotionSequenceCurveKey *second);
void MOTN_InterpolateCubicPosition(float amount, Vector3 *output, MotionNodeRuntime *source, MotionNodeRuntime *active);

#endif

#endif
