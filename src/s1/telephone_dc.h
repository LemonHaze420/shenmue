#if !defined(__cplusplus) && !defined(SHENMUE_S1_TELEPHONE_DC_HPP)
#define SHENMUE_S1_TELEPHONE_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/telm_dc.h"

#define COMPONENT_TELM ((shen_name)(SHEN_NAME4('T', 'E', 'L', 'M')))
#define TELEPHONE_LEFT_COEFFICIENTS ((shen_name)(SHEN_NAME4('T', 'E', 'L', 'L')))
#define TELEPHONE_RIGHT_COEFFICIENTS ((shen_name)(SHEN_NAME4('T', 'E', 'L', 'R')))
#define TELEPHONE_ANGLE_UNITS_PER_DEGREE 182.04443f
extern const int32_t kTelephoneHandCueTable[10];

extern const char kTelephoneDialStrings[12][2];
extern const char kTelephoneDialGlyphs[12][3];
#if SHENMUE_IS_S1 && (!defined(SHENMUE_S1_SHC) || (!defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)))
#define TELEPHONE_DIAL_BLANK "\xa1\xa1"
#else
#define TELEPHONE_DIAL_BLANK "  "
#endif

struct FcvSplineChannel {
    int32_t keyCount;
    float times[2];
    float values[2];
    float slopes[2];
};
struct TelmHandSequence {
    Character *target;
    HandModelWork *hand;
    int32_t state;
    int32_t previousState;
    float frame;
    int32_t reverse;
    int32_t finished;
    SHEN_BYTE retained1c[4];
    int32_t sequenceId;
    float startFrame;
    float endFrame;
    float frameStep;
    float blendFrames;
    float restartBlendFrames;
    int32_t blendPending;
    int32_t loop;
    int32_t cuesEnabled;
    int32_t firstCuePlayed;
    int32_t secondCuePlayed;
    int32_t channelDone[6];
    float frameCounter;
    FcvSplineChannel channels[6];
    FcvSplineReader readers[6];
    SHEN_BYTE *coefficientPool;
};
struct TelephoneAuthSequence {
    uint32_t flags;
    FcvSplineChannel eyeX;
    FcvSplineChannel eyeY;
    FcvSplineChannel eyeZ;
    FcvSplineChannel targetX;
    FcvSplineChannel targetY;
    FcvSplineChannel targetZ;
    FcvSplineChannel roll;
    FcvSplineChannel fieldOfView;
};
struct TelephoneScriptParameters {
    uint32_t command;
    uint32_t owner;
    int32_t argument;
    int32_t mode;
};
struct TelephoneUiData {
    void *cordBinding;
    float segmentLength;
    int32_t segmentCount;
    float swayAccumulator;
    Vector3 receiverRotatedPosition;
    Vector3 characterRotatedPosition;
    Vector3 previousMidpoint;
    Vector3 midpointBias;
    int32_t arcAngle;
    float arcRadius;
    float arcOffset;
};
struct TelephoneWork {
    int32_t active;
    int32_t motionFlag0Enabled;
    int32_t internalFlag8;
    int32_t dialDisplayDirty;
#if SHENMUE_IS_S1
    uint32_t retained10;
#endif
    ScenarioContext *scriptContext;
    InputSlot *padInput;
    int32_t cleanup;
    int32_t coinChargeApplied;
#if SHENMUE_IS_S1
    int32_t pauseCountdown;
    int32_t audioResetLatched;
    int32_t mainRanLastFrame;
    SHEN_BYTE retained30[0x48];
#else
    SHEN_BYTE retained20[0x48];
#endif
    int32_t helpTokenId;
    int32_t savedHelpTokenId;
    int32_t savedButtonId;
    int32_t phoneVariant;
    int32_t savedCpctAnimState;
    int32_t playerOwnedFrame;
    Task *scenarioTask;
    Mt5Object *hmdl;
    SHEN_BYTE retained88[4];
    int32_t initialDialYaw;
    float receiverBaseY;
    float receiverLiftedY;
    Character *currentPeerNode;
    int32_t currentPeerMode;
    Character *ownerTaskData;
    Character *ownerNode;
    Character *cameraNode;
    Character *receiverNode;
    Vector3i savedOwnerRot;
    Vector3i savedCameraRot;
    void *handMotionTaskData;
    Vector3 ownerSplinePosition;
    Vector3 dialHomePosition;
    Vector3 dialFollowPosition;
    Vector3 numberDisplayPosition;
    Vector3 digitPopupPosition;
    Vector3 alternateReceiverPosition;
    SHEN_BYTE retained114[0x18];
    int32_t state;
    int32_t stateFrame;
    int32_t previousFrameState;
    int32_t previousState;
    int32_t ringAudioPhase;
    float ringAudioTimer;
    int32_t selectionIdleTimer;
    int32_t stateTimer;
    int32_t dialTargetYawVelocity;
    int32_t dialTargetDigitDelta;
    int32_t dialTargetYaw;
    int32_t dialYawVelocity;
    int32_t dialDigitIndex;
    int32_t savedDialDigitIndex;
    int32_t dialCurrentYaw;
    int32_t digitDisplaySideToggle;
    int32_t digitDisplayBlinkCounter;
    TelmHandSequence ownerSequence;
    TelmHandSequence cameraSequence;
    char dialedDigits[12];
    int32_t dialedDigitsDirty;
    char phoneBookEntries[32][11];
    TelephoneAuthSequence authSequence;
    float receiverAnimTimer;
    Vector3 callAuthStartPosition;
    Vector3 callAuthEndPosition;
    Vector3 authEyePosition;
    Vector3 authTargetPosition;
    Vector3 defaultReceiverPosition;
    Vector3 defaultReceiverRotation;
    Vector3 dialAuthStartPosition;
    Vector3 dialAuthEndPosition;
    Mt5Object *receiverCordNode;
    Mt5Object *handsetCordNode;
    int32_t customReceiverPoseEnabled;
    Vector3 customReceiverOffset;
    Vector3i customReceiverRotation;
    TelephoneUiData phoneUi;
};

void TELM_Allocate(Character *character, int32_t variant);
void TELM_Callback(Character *character, void *payload);
void TELM_Destroy(Character *character, void *payload);
void TELM_Draw(Character *character);
void TELM_DrawCord(Character *character, TelephoneWork *work);
void TELM_Main(Character *character, TelephoneWork *work);
void TELM_Cleanup(TelephoneWork *work);
void TELM_ClearPhoneBook(TelephoneWork *work);
void TELM_InitializeCord(TelephoneUiData *work, void *model, int32_t segments, float length);
void TELM_UpdateCord(TelephoneUiData *work, const Vector3 *receiver, const Vector3 *character);
void TELM_DrawCordSegments(TelephoneUiData *work);
void TELM_StartHandSequence(TelmHandSequence *sequence, Character *target, const Vector3 *start, const Vector3 *end, float duration,
    const Vector3i *startRotation, const Vector3i *endRotation, float rotationDuration, int32_t sequenceId, float startFrame, float endFrame, float frameStep,
    float blendFrames, float restartBlendFrames, int32_t loop, int32_t cuesEnabled);
void TELM_UpdateHandSequence(TelephoneWork *work, TelmHandSequence *sequence);
void TELM_UpdateDialDisplay(TelephoneWork *work);
#if SHENMUE_IS_S1
void TELM_RequestDialDisplayRefresh(TelephoneWork *work);
void TELM_EnterDialSelection();
void TELM_LeaveDialSelection();
#endif
int32_t TELM_FindDialMatch(TelephoneWork *work);
bool TELM_IsCameraSettled(TelephoneWork *work);
void TELM_GetDialFollowPosition(TelephoneWork *work, Vector3 *output, const Vector3 *input, int32_t yaw);
void TELM_StartCameraSequence(TelephoneWork *work, const Vector3 *eye, const Vector3 *target, float duration);
void TELM_SetTargetTaskAndMode(TelephoneWork *work, uint32_t ownerId, uint32_t targetId, int32_t mode);
void TELM_ClearTargetTask(TelephoneWork *work, uint32_t ownerId);
void TELM_LoadHandMotionAndSetup(TelephoneWork *work, uint32_t ownerId);
int32_t TELM_AddPhoneBookEntry(TelephoneWork *work, const char *number);
void Script_TELMUtils(ScenarioContext *context, void *parameters);

#endif

#endif
