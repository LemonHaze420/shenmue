#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_SEQUENCE_DC_HPP)
#define SHENMUE_S1_MOTION_SEQUENCE_DC_HPP

#include "shenmue_dc.h"
#include "s1/motion_cubic_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_dc.h"

extern const MotionSequenceCurveKey kMotionSequenceHandCurve[5];
extern const MotionSequenceCurveKey kMotionSequenceRootCurve[4];
extern Vector3 g_motnSequenceRightAnkle;
extern Vector3 g_motnSequenceLeftAnkle;
extern Vector3 g_motnSequenceRoot;
extern int16_t g_motnSequenceYaw;
float MOTN_EvaluateSequenceCurve(float time, int32_t count, const MotionSequenceCurveKey *keys);
void MOTN_UpdateSequenceAnchors(MotionNodeRuntime *source, MotionNodeRuntime *active);

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"

#define COMPONENT_XMPT ((shen_name)(SHEN_NAME4('X', 'M', 'P', 'T')))
#define COMPONENT_YMPT ((shen_name)(SHEN_NAME4('Y', 'M', 'P', 'T')))
#define COMPONENT_WMPT ((shen_name)(SHEN_NAME4('W', 'M', 'P', 'T')))
#define COMPONENT_VMPT ((shen_name)(SHEN_NAME4('V', 'M', 'P', 'T')))

struct CharacterMoveRequestWork {
    Vector3 targetPosition;
    Vector3 workPosition;
    int32_t state;
    uint32_t mode;
    int32_t animationId;
    uint32_t locomotionPayload[24];
    uint32_t directionBit;
    int32_t targetYaw;
    int32_t yawDelta;
    int32_t currentYaw;
    float playbackRate;
    float savedPlaybackRate;
    float distance;
    float startFrame;
};






struct MotionSequenceWork {
    uint32_t state;
    Vector3 targetPosition;
    int32_t targetYaw;
    int32_t animationFlags;
    uint32_t directionBit;
    int32_t yawDelta;
    float startFrame;
    float distance;
    float playbackRate;
    SHEN_BYTE retained2c[4];
};



struct MotionPointWork {
    Vector3 targetPosition;
    Vector3 residualPosition;
    uint32_t state;
    uint32_t animationId;
    float transitionFrames;
    float playbackRate;
    float originalPlaybackRate;
};


extern uint32_t g_initializeCubicSequence;
extern uint32_t g_cubicSequenceDirection;
extern int16_t g_cubicSequenceYaw;
extern float g_cubicSequenceDistance;
void freeTalkConv_SetMoveAndFacingConstraint(Character *character, const Vector3 *target, int32_t yaw, int32_t animationFlags, float startFrame,
    float playbackRate, float distance, int32_t forceAnimation);
void SetupAnimationSequence(Character *character, MotionSequenceWork *sequence);
void ManageStateEndAnimations(Character *character, CharacterMoveRequestWork *work);

void HandleMapControlTaskStateTransition(Character *character, MotionPointWork *point);
void WMPT_Request(Character *character, const Vector3 *target, uint32_t animationId, float rate);
bool WMPT_IsActive(Character *character);
void charaReleaseMoveRequestLook(Character *character, SHEN_CONST CharacterMoveRequestWork *work);
bool charaHasBlockingTPMRequest(Character *character);
void charaCancelMoveRequest(Character *character, int32_t keepPosition);

bool charaIsActiveMode(Character *character, int32_t mode);

#endif

#endif
