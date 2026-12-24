#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_KEYFRAMES_DC_HPP)
#define SHENMUE_S1_MOTION_KEYFRAMES_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/motion_rigs_dc.h"
#else
#endif

struct MotnAnimationHeader {
    uint16_t attribute;
    uint16_t sourceRig;
    uint16_t block2Offset;
    uint16_t block3Offset;
    uint16_t block4Offset;
    uint16_t block5Offset;
};
struct MotnKeyframeChannel {
    uint16_t present;
    int16_t keyframeCount;
    const uint8_t *block3Bytes;
    const uint16_t *block3Words;
    const uint8_t *block4Data;
    const uint16_t *block5Begin;
    const uint16_t *block5Cursor;
    const uint16_t *block5End;
};
struct MotnKeyReference {
    const uint16_t *data;
    float time;
    uint8_t type;
    SHEN_BYTE retained09[3];
};
struct MotnCurveKey {
    float time;
    int16_t leftSlope;
    int16_t rightSlope;
    int16_t value;
};
struct MotnCurveInterval {
    MotnKeyReference first;
    MotnKeyReference second;
};







SHEN_INLINE constexpr float kMotionFrameDuration = 0.03333333f;
extern uint16_t g_motnDecodeFrameCount;
extern const uint16_t *g_motnDecodeInstructions;
extern const uint8_t *g_motnDecodeBlock2Bytes;
extern const uint16_t *g_motnDecodeBlock2Words;
extern const uint8_t *g_motnDecodeBlock3Bytes;
extern const uint16_t *g_motnDecodeBlock3Words;
extern const uint8_t *g_motnDecodeBlock4;
extern const uint16_t *g_motnDecodeBlock5;
extern int32_t g_motnFrameCount;
void MOTN_ReadKeyframeData(MotnKeyframeChannel *channel);
void MOTN_ConstructCurveKey(const MotnKeyReference *source, MotnCurveKey *destination);
float MOTN_InterpolateCurveKeys(const MotnCurveKey *first, const MotnCurveKey *second, float time);
#if SHENMUE_IS_DEMO
float MOTN_EvaluateCurveInterval(const MotnCurveInterval *interval, float time, int8_t mode);
#else
extern const float kMotionRigRootHeights[21];
extern int32_t g_motnHasYValue;
extern int32_t g_motnHoldShortIntervals;
float MOTN_InterpolateCurveSlope(const MotnCurveKey *first, const MotnCurveKey *second, float time);
float MOTN_ReadCurveIntervalSlope(const MotnCurveInterval *interval, float time, int32_t mode);
float MOTN_EvaluateKeyframeSlope(MotnKeyframeChannel *channel, float time);
float MOTN_InterpolateCurveInterval(const MotnCurveInterval *interval, float time);
float MOTN_ReadCurveIntervalEnd(const MotnCurveInterval *interval);
float MOTN_ReadCurveIntervalStart(const MotnCurveInterval *interval);
void MOTN_ReadRootPosition(uint16_t animationId, int32_t rig, float frame, Vector3 *position);
void MOTN_ReadRootPositionAtStart(uint16_t animationId, int32_t rig, Vector3 *position);
void MOTN_ReadRootPositionAtStart3D(uint16_t animationId, int32_t rig, Vector3 *position);
void MOTN_ReadRootPositionAtEnd(uint16_t animationId, int32_t rig, Vector3 *position);
void MOTN_ReadRootPositionAtEnd3D(uint16_t animationId, int32_t rig, Vector3 *position);
void MOTN_ReadRootPositionAtFrame_Vector3Ptr(uint16_t animationId, uint32_t rig, float frame, Vector3 *position);
void MOTN_ReadRootPositionAtFrame3D(uint16_t animationId, int32_t rig, float frame, Vector3 *position);
#endif
float MOTN_CalculateKeyframeForTime(MotnKeyframeChannel *channel, float time);
#if SHENMUE_IS_DEMO
void MOTN_ReadRootPositionAtFrame_Vector3Ptr(uint16_t animationId, int32_t rig, float frame, Vector3 *position);
void MOTN_ReadRootPositionAtStart(uint16_t animationId, int32_t rig, Vector3 *position);
void MOTN_ReadRootPositionAtEnd(uint16_t animationId, int32_t rig, Vector3 *position);
#endif

#endif

#endif
