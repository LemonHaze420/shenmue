#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_FBGG_HPP)
#define SHENMUE_S1_TASK_FBGG_HPP
#include "shenmue_dc.h"
#include "s1/input_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/model_loader_dc.h"
#else
#include "s1/mt5_types_dc.h"
#endif
#include "s1/task/char_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define kFBGGComponent ((uint32_t)(SHEN_NAME4('V', 'E', 'H', 'I')))

#pragma pack(push, 4)

struct FBGGRoadCrossSection {
    Vector3 left;
    Vector3 right;
};

struct FBGGSegmentHeightRange {
    float baseHeight;
    int32_t start;
    int32_t end;
};

struct FBGGWork {
    uint32_t riderEngaged;
    uint32_t reserved004;
    int32_t speedTier;
    float reserved00c;
    float reserved010;
    float reserved014;
    uint32_t reserved018;
    Vector3 modelNode22Position;
    Vector3 modelNode17Position;
    Vector3 modelNode15Position;
    const FBGGRoadCrossSection *roadSections;
    int32_t engineSoundBank;
    int32_t brakeSoundBank;
    int32_t driftSoundBank;
    int32_t edgeScrapeSoundBank;
    int32_t edgeScrapeLateSoundBank;
    uint32_t previousSteeringInput;
    uint32_t initializeRequested;
    uint32_t exitRequested;
    uint32_t gaugeDecayTier;
    Vector3 lienProxyPosition;
    Vector3i lienProxyRotation;
    float gaugeDecay;
    int32_t roadSegmentIndex;
    float steeringAngle;
    float steeringVelocity;
    float previousSteeringTarget;
    int32_t driftAccumulator;
    int32_t weaveAccumulator;
    Vector3 roadEdgeContactPosition;
    uint32_t roadEdgeContact;
    Vector3 shadowProxyPosition;
    Vector3i shadowProxyRotation;
    int32_t roadEdgeContactDebounce;
};

#pragma pack(pop)





























extern Character *g_pTempFBGGChara;
extern int32_t g_fbggRiderMotionState;
extern float g_fbggGauge;
extern int32_t g_fbggRideHeading;
extern int32_t g_motnCameraFollowAngle;
extern uint32_t g_vehicleRideFrameCount;
#if SHENMUE_IS_S1
uint32_t VEHI_GetRideFrameCount();
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
Vector3 *VEHI_GetAnkleTarget(int32_t side);
#else
extern Vector3 g_vehicleRightAnkleTarget;
extern Vector3 g_vehicleLeftAnkleTarget;
#endif

FBGGWork *FBGG_GetWork(Character *character);
void LoadAndSetupFBGG(Character *character);
void FBGG_Callback(Character *character, void *rawWork);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void FBGG_LoadSoundBanks(FBGGWork *work);
void FBGG_EnterFollowerControl();
int32_t FBGG_GetCameraFollowAngle();
void Recursive_TranslateScaleRotate(const Mt5Object *node);
void Recursive_TranslateScaleRotate_LocalToWorld(const Mt5Object *node, Vector3 *output);
int32_t FBGG_CaptureModelNodePositions(Mt5Object *model, FBGGWork *work);
void ryoUpdateFollower(Character *rider, InputSlot *input);
#if defined(SHENMUE_S1_SHC)
uint32_t VEHI_GetPathHeading(float x, float z);
int32_t BuildMOTNNodeWorldTransforms(Mt5Object *root, const Vector3 *translation, const Vector3i *euler, SHEN_CREF(Vector3) offset, float pitchDegrees);
#else
int32_t BuildMOTNNodeWorldTransforms(Mt5Object *root, SHEN_CREF(Vector3) translation, SHEN_CREF(Vector3i) euler, SHEN_CREF(Vector3) offset, float pitchDegrees);
#endif
int32_t VEHI_GetModelRideMode(Mt5Object *model);
#else
void Recursive_TranslateScaleRotate(SHEN_CREF(Mt5RuntimeNode) node);
void Recursive_TranslateScaleRotate_LocalToWorld(SHEN_CREF(Mt5RuntimeNode) node, Vector3 *output);
int32_t FBGG_CaptureModelNodePositions(Mt5RuntimeNode *model, FBGGWork *work);
void ryoUpdateFollower(Character *rider, const InputSlot *input);
int32_t BuildMOTNNodeWorldTransforms(
    Mt5RuntimeNode *root, SHEN_CREF(Vector3) translation, SHEN_CREF(Vector3i) euler, SHEN_CREF(Vector3) offset, float pitchDegrees);
#endif

#endif
