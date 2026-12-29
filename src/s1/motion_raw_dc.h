#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_RAW_DC_HPP)
#define SHENMUE_S1_MOTION_RAW_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_keyframes_dc.h"

struct MotionRawFrameContext {
    SHEN_BYTE retained00[4];
    Vector3 rootPosition;
    const int16_t *currentWords[2];
    const int16_t *nextWords[2];
    const int16_t *previousWords;
    const int16_t *currentRecord;
    const int16_t *nextRecord;
    const int16_t *referenceRecord;
    const int16_t *referenceNextRecord;
    float fraction;
    float referenceFraction;
    SHEN_BYTE retained3c[12];
    int32_t entityYaw;
    SHEN_BYTE retained4c[4];
#if SHENMUE_IS_DEMO
    int16_t headLookPrevious;
    int16_t headLookBlendTimer;
#endif
    uint8_t secondaryNodeId;
    int8_t visible;
    uint16_t flags;
};
#if SHENMUE_IS_DEMO


#else




#endif



extern uint32_t g_motnRawIKFlag;
extern uint32_t g_motnRawParentUnrotated;
extern Matrix4x4 g_motnRawBlendStart;
extern Matrix4x4 g_motnRawBlendEnd;
extern Matrix4x4 g_motnRawLookStart;
extern Matrix4x4 g_motnRawLookEnd;
extern Matrix4x4 g_motnRawLookBlend;
#if SHENMUE_IS_DEMO
void MOTN_ResolveRawFrame(MotionInformationPrefix *motion, MotionRawFrameContext *context);
void MOTN_ReadRawRootPosition(MotionInformationPrefix *motion, MotionRawFrameContext *context);
int32_t MOTN_TestRawRootVisibility(MotionInformationPrefix *motion, MotionRawFrameContext *context, int8_t stage);
void MOTN_ApplyRawRootTransform(MotionInformationPrefix *motion, SHEN_CONST MotionRawFrameContext *context, MotionNodeRuntime *node);
#else
void MOTN_ResolveRawFrame(MotionInformationWork *motion, MotionRawFrameContext *context);
void MOTN_ResolveRawSecondaryFrame(MotionInformationWork *motion, MotionRawFrameContext *context);
void MOTN_ReadRawRootPosition(MotionInformationWork *motion, MotionRawFrameContext *context);
int32_t MOTN_TestRawRootVisibility(MotionInformationWork *motion, MotionRawFrameContext *context, int8_t stage);
void MOTN_ApplyRawRootTransform(MotionInformationWork *motion, SHEN_CONST MotionRawFrameContext *context, MotionNodeRuntime *node);
void MOTN_ApplyRawBlendRoot(MotionInformationWork *motion, MotionNodeRuntime *source, MotionNodeRuntime *active, SHEN_CONST MotionRawFrameContext *context);
#endif
void MOTN_ResolveRawWords(MotionRawFrameContext *context, uint32_t animation, int32_t frame, int32_t slot);
void MOTN_ResolveRawPreviousWords(MotionRawFrameContext *context, uint32_t animation, int32_t frame);
void MOTN_ResolveRawRecords(MotionRawFrameContext *context, uint32_t animation, int32_t frame);
void MOTN_ResolveRawReferenceRecords(MotionRawFrameContext *context, uint32_t animation, int32_t frame);
void MOTN_SampleRawEuler(MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next, int32_t channel, uint32_t mirror,
    int32_t *euler, int32_t secondary);
int32_t MOTN_MirrorRawAxis(int32_t angle, uint8_t kind, int32_t axis);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void MOTN_ApplyRawHeadLook(Vector3 *rootOffset, MotionNodeRuntime *node);
#else
void MOTN_ApplyRawHeadLook();
#endif
void MOTN_EvaluateRawNode(MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next);
void MOTN_EvaluateRawBlendNode(MotionNodeRuntime *source, MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next);

void MOTN_EvaluateRawSecondaryNode(MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next);

#endif

#endif
