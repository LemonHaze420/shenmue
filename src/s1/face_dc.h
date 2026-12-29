#if !defined(__cplusplus) && !defined(SHENMUE_S1_FACE_HPP)
#define SHENMUE_S1_FACE_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define COMPONENT_FACE ((shen_name)(SHEN_NAME4('F', 'A', 'C', 'E')))
extern const uint8_t kFaceVisemeMap[6];

struct FaceLipCue {
    int16_t viseme;
    int16_t reserved02;
    int16_t duration;
    int16_t reserved06;
};

struct FaceClipControllerState {
    FaceLipCue *generatedLipCues;
    CharacterPoseCallback characterFaceHandler;
    uint8_t flags;
    uint8_t automaticLipSync;
    int16_t characterSlot;
    Mt5Object *clip;
    uint8_t startState;
    uint8_t faceMorphPending;
    uint8_t alternatingShape;
    uint8_t activeSequenceState;
    int16_t shapeDuration;
    int16_t blendDuration;
    int16_t halfDuration;
    int16_t reserved1a;
    int16_t visemeIndex;
    int16_t channelTag;
    FaceLipCue *activeLipCues;
    int16_t cueIndex;
    int16_t rotationFrame;
    int16_t rotationFrames;
    SHEN_BYTE retained2a[2];
    uint32_t rotationY;
    uint32_t targetRotationY;
    uint32_t rotationStep;
    uint8_t rotationState;
    int8_t variant;
    uint8_t morphComplete;
    SHEN_BYTE retained3b[3];
    int16_t channelIndex;
    FaceVertexRecord *channelVertices;
};

struct FtblChannelRigRecord {
    Vector3 restPosition;
    uint32_t solverKind;
    Vector3 targetPosition;
    Vector3 euler;
    float firstSegmentLength;
    float secondSegmentLength;
};
struct FmotChannelDescriptor {
    int16_t keyCountX;
    int16_t keyIndexX;
    int16_t keyCountY;
    int16_t keyIndexY;
    int16_t keyCountZ;
    int16_t keyIndexZ;
};
struct FmotChannelKey {
    int16_t frame;
    uint16_t incomingTangent;
    uint16_t outgoingTangent;
    uint16_t value;
};

struct FtblBlendHeader {
    int32_t *counts;
    int32_t *indices;
    float *weights;
};

struct FaceVertexRecord {
    Vector3 position;
    Vector3 normal;
};

struct FaceBlinkControl {
    uint8_t state;
    uint8_t dirty;
    uint8_t shape;
    uint8_t mode;
    int16_t frame;
    int16_t duration;
    int16_t interval;
};

struct FaceWork {
    char faceName[0x10];
    char faceTableName[0x10];
    Mt5Object *model;
    Mt5Object *head;
    uint32_t programIndex;
    int16_t eyeFrame;
    int16_t frameCount;
    uint8_t eyeMode;
    uint8_t cacheIndex;
    uint8_t flags32;
    uint8_t flags33;
    SHEN_BYTE retained34[4];
    uint32_t state38;
    uint32_t state3c;
    uint32_t state40;
    union {
        FaceBlinkControl blink;
        struct {
            uint8_t blinkState;
            uint8_t blinkDirty;
            uint8_t blinkShape;
            uint8_t blinkMode;
            int16_t blinkFrame;
            int16_t blinkDuration;
            int16_t blinkInterval;
        } u;
    } u;
    int16_t retained4e;
    int16_t retained50;
    uint8_t lookFlags;
    SHEN_BYTE retained53;
    Vector3 lookTarget;
    Mt5Object *leftEye;
    Mt5Object *rightEye;
    SHEN_BYTE retained68[4];
    int32_t leftEyeYaw;
    int32_t leftEyeRoll;
    SHEN_BYTE retained74[4];
    int32_t rightEyeYaw;
    int32_t rightEyeRoll;
    SHEN_BYTE retained80[4];
    int32_t leftEyeTargetYaw;
    int32_t leftEyeTargetRoll;
    SHEN_BYTE retained8c[4];
    int32_t rightEyeTargetYaw;
    int32_t rightEyeTargetRoll;
    SHEN_BYTE retained98[4];
    int32_t leftEyeYawStep;
    int32_t leftEyeRollStep;
    SHEN_BYTE retaineda4[4];
    int32_t rightEyeYawStep;
    int32_t rightEyeRollStep;
    int32_t pitchMaximum;
    int32_t pitchMinimum;
    int32_t leftYawMaximum;
    int32_t leftYawMinimum;
    int32_t rightYawMaximum;
    int32_t rightYawMinimum;
    int16_t lookBlendFrames;
    int16_t lookBlendFrame;
    uint16_t dialogueSlot;
    SHEN_BYTE retainedce[2];
    FtblChannelRigRecord *channelRigs;
    FtblBlendHeader *blendHeader;
    int32_t vertexCount;
    SHEN_BYTE retaineddc[4];
    uint32_t geometryState;
    SHEN_BYTE retainede4[4];
    uint8_t *eyeVertexFlags;
    FaceVertexRecord *vertices;
    Vector3 *targets;
    Vector3 *deltas;
};

struct FmotProgramHeader {
    int32_t eyeChannelTableOffset;
    int32_t mouthChannelTableOffset;
    uint32_t keyRecordCount;
    int32_t nextProgramOffset;
};

struct FaceBlendState {
    FaceVertexRecord *vertices;
    Vector3 *deltas;
    Vector3 *targets;
    int16_t vertexCount;
    int16_t eyeBlendFrame;
    int16_t eyeBlendFrames;
    int16_t mouthBlendFrame;
    int16_t mouthBlendFrames;
    SHEN_BYTE retained16[2];
};
struct FaceCalcContext {
    const void *channelRigs;
    uint32_t blendFrameCount;
    SHEN_BYTE reserved08[4];
    const void *eyeChannels;
    const void *mouthChannels;
    int32_t channelCount;
    const SHEN_BYTE *program;
};

extern FaceBlendState g_faceBlendStates[8];

SHEN_INLINE constexpr shen_name MAPINFO_HGML = SHEN_NAME4('H', 'G', 'M', 'L');
#define TASK_FMOT ((shen_name)(SHEN_NAME4('F', 'M', 'O', 'T')))
#define TASK_FF80 ((shen_name)(SHEN_NAME4('F', 'F', '8', '0')))
#if SHENMUE_IS_S1
#define AREA_JU00 ((shen_name)(SHEN_NAME4('J', 'U', '0', '0')))
extern int16_t g_faceMotionProgramCount;
#endif
extern FaceCalcContext g_faceCalcContext;
extern void *g_faceHighPolyMapChunk;
extern FaceVertexRecord *g_faceVertexCopies[8];
extern Vector3 *g_faceRestPositions[8];
extern Vector3 *g_faceTargetPositions[8];
extern Vector3 *g_faceBlendDeltas[8];
extern uint8_t *g_faceEyeVertexFlags[8];
extern Vector3 *g_faceEyePassPositions;
extern SHEN_BYTE *g_faceTableFiles[8];
extern uint32_t g_faceTableBindings[8][5];
extern int32_t g_clipperGlobalFlag;
extern uint8_t g_faceLookLimitFlag;
void FACE_Allocate(Character *character, const char *faceName);
void FACE_Callback(Character *character, void *payload);
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void FACE_Calc(int32_t eyeFrame, int32_t mouthFrame, FtblChannelRigRecord **rigs, const FaceCalcContext *context, const Vector3 *restPositions, Vector3 *eyePass);
void FACE_PrecomputeBlendDeltasForVariant(FtblChannelRigRecord **rigs, FaceBlinkControl *blink, FaceClipControllerState *clip, FaceBlendState *blend);
uint8_t FACE_AccumulateOrFinalizeBlends(FtblChannelRigRecord **rigs, const FaceBlinkControl *blink, const FaceClipControllerState *clip, FaceBlendState *blend);
#else
void FACE_Calc(int32_t eyeFrame, int32_t mouthFrame, FaceWork *face, const FaceCalcContext *context, const Vector3 *restPositions);
void FACE_PrecomputeBlendDeltasForVariant(FaceWork *face, FaceClipControllerState *clip, int8_t commandCount);
uint8_t FACE_AccumulateOrFinalizeBlends(const FaceWork *face, const FaceClipControllerState *clip, FaceBlendState *blend);
#endif

void FACE_InitializeWork(FaceWork *face);
void FACE_ApplyScriptMorph(Character *character, int16_t channel, int16_t morph, int32_t timing);
void FACE_SetLookTarget(Character *character, const Vector3 *target, int16_t frames, uint8_t mode);
Mt5Object *FACE_FindModelNode(Mt5Object *node, int32_t kind);
struct FaceLookState;
void FACE_ComputeLookTarget(Character *character, struct FaceLookState *look);
void FACE_AdvanceLookAtState(struct FaceLookState *look);
void FACE_SetExpressionState(FaceWork *face, int32_t mode, int32_t pattern, int32_t frames);
void FACE_SetBlinkState(FaceBlinkControl *blink, uint8_t mode, int16_t duration, uint8_t flags);
void FACE_DrawGeometry(FaceWork *face, float opacity);
uint32_t FACE_DrawBodyNode(Mt5Object *node, float opacity);
void CLIP_Allocate(Character *character);
void CLIP_InitializeWork(FaceClipControllerState *clip);
void CalcFACE(Character *character, void *data);
void faceEntry(Character *character);
void faceBindNewPhoneme(FaceClipControllerState *clip);
void faceAdvanceSequence(FaceClipControllerState *clip);
Mt5Object *FindTaggedNode(Mt5Object *model, int16_t tag);
Mt5Object *FindTaggedSibling(Mt5Object *model, int16_t tag);
Mt5Object *FaceFindMouthClip(Mt5Object *model, int16_t tag, int16_t siblingIndex, int16_t variantIndex);
void FaceBindToChannel(FaceClipControllerState *clip, Mt5Object *model);
void FacePrecomputeDeltas(FaceClipControllerState *clip, int16_t frameCount);
int32_t FaceUpdateDeltaXYZ(KutiScratchBank *bank);
void FaceAttach(FaceClipControllerState *clip, Mt5Object *model);
void FaceUpdate(Mt5Object *model, FaceClipControllerState *clip);
void faceUpdateStateMachine(Mt5Object *model, FaceClipControllerState *clip);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "common/math_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/char_dc.h"
#include "s1/model_loader_dc.h"

SHEN_INLINE SHEN_CONSTEXPR const char *kTrialFaceDemoPrograms[8] = {
    "TALK_S.BIN", "TALK_Y.BIN", "TALK_R.BIN", "TALK_SS.BIN", "TALK_G.BIN", "TALK_K.BIN", "TALK_C.BIN", "TALK_O.BIN"};

extern uint8_t g_faceFlags;
extern char g_defaultFaceModelNames[2][16];
extern char g_defaultFaceTableNames[2][16];
extern FaceMotionStartupProgram g_faceMapMotionPrograms[8];
void FACE_InitializeMap();

void Clipper_SetGlobalFlag(int32_t value);
int32_t Clipper_GetGlobalFlag();
FaceWork *FACE_GetWork(Character *character);
void FACE_UpdateExpression(Character *character, int32_t mode, int32_t pattern, int32_t frames);
void FACE_SetLcgState(Character *character, int32_t mode, int32_t interval, int32_t flags);
uint8_t facemot(FaceWork *face);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"
#include <stdbool.h>
#include <stdint.h>
FaceWork *FACE_GetWork(Character *character);
uint8_t facemot(FaceWork *face);
FaceClipControllerState *CLIP_GetWork(Character *character);
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
#if defined(SHENMUE_S1_SHC)
uint8_t FACE_FindCacheSlotByModelName(const char *filename, int32_t reserved);
#else
uint8_t FACE_FindCacheSlotByModelName(const char *filename);
#endif
#endif

void FACE_ConfigureClip(FaceClipControllerState *clip, int8_t mode, uint8_t automatic);
void CLIP_BeginRotationTween(FaceClipControllerState *clip, uint32_t target, int32_t duration);
void CLIP_StopRotationTween(FaceClipControllerState *clip);

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
typedef struct FaceLookState {
    FaceBlinkControl blink;
    int16_t retained0a;
    int16_t retained0c;
    uint8_t lookFlags;
    SHEN_BYTE retained0f;
    Vector3 lookTarget;
    Mt5Object *leftEye;
    Mt5Object *rightEye;
    SHEN_BYTE retained24[4];
    int32_t leftEyeYaw;
    int32_t leftEyeRoll;
    SHEN_BYTE retained30[4];
    int32_t rightEyeYaw;
    int32_t rightEyeRoll;
    SHEN_BYTE retained3c[4];
    int32_t leftEyeTargetYaw;
    int32_t leftEyeTargetRoll;
    SHEN_BYTE retained48[4];
    int32_t rightEyeTargetYaw;
    int32_t rightEyeTargetRoll;
    SHEN_BYTE retained54[4];
    int32_t leftEyeYawStep;
    int32_t leftEyeRollStep;
    SHEN_BYTE retained60[4];
    int32_t rightEyeYawStep;
    int32_t rightEyeRollStep;
    int32_t pitchLimits[2];
    int32_t leftYawMaximum;
    int32_t leftYawMinimum;
    int32_t rightYawMaximum;
    int32_t rightYawMinimum;
    int16_t lookBlendFrames;
    int16_t lookBlendFrame;
} FaceLookState;

typedef struct FaceEyeBlock {
    SHEN_BYTE retained00[28];
    Mt5Object *leftEye;
    Mt5Object *rightEye;
    SHEN_BYTE retained24[28];
    int32_t leftEyeTargetYaw;
    int32_t leftEyeTargetRoll;
    SHEN_BYTE retained48[4];
    int32_t rightEyeTargetYaw;
    int32_t rightEyeTargetRoll;
    SHEN_BYTE retained54[24];
    int32_t pitchMaximum;
    int32_t pitchMinimum;
    int32_t leftYawMaximum;
    int32_t leftYawMinimum;
    int32_t rightYawMaximum;
    int32_t rightYawMinimum;
} FaceEyeBlock;

typedef struct FaceGeometryBlock {
    FtblChannelRigRecord *channelRigs;
    FtblBlendHeader *blendHeader;
    int32_t vertexCount;
    SHEN_BYTE retained0c[4];
    uint32_t geometryState;
    SHEN_BYTE retained14[4];
    uint8_t *eyeVertexFlags;
    FaceVertexRecord *vertices;
    Vector3 *targets;
    Vector3 *deltas;
} FaceGeometryBlock;
#endif

#endif
