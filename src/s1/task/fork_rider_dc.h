#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_FORK_RIDER_DC_HPP)
#define SHENMUE_S1_TASK_FORK_RIDER_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "s1/model_loader_dc.h"
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define COMPONENT_VEHI ((shen_name)(SHEN_NAME4('V', 'E', 'H', 'I')))

struct VehicleWork {
    int32_t state;
    Character *attachedCharacter;
    Vector2 *pathPoints;
    float maxSpeed;
    float speedScale;
    float currentSpeed;
    int32_t controlProfile;
    int32_t retained1c;
    int32_t rollPhase;
    int32_t smoothedYawDelta;
    int32_t targetYawDelta;
    int32_t yaw;
    int32_t stopAtPathEnd;
    int32_t taskState;
    int32_t riderPoseMode;
    int32_t pathCount;
    int32_t pathIndex;
    uint32_t rideMotionIds[4];
    int32_t centerConstraintEnabled;
};
#if SHENMUE_IS_DEMO
struct BicycleWork {
    int32_t riderEngaged;
    int32_t rideMode;
    int32_t speedTier;
    float motionOffset;
    float steeringOffset;
    float steeringVelocity;
    float pitch;
    Vector3 modelNode22Position;
    Vector3 modelNode17Position;
    Vector3 modelNode15Position;
};
struct VehicleRiderGlobals {
    int32_t state;
    int32_t retained04;
    int16_t mountSide;
    int16_t retained0a;
    int32_t mountSideLocked;
    int32_t yaw;
    Character *vehicle;
    Mt5Object *model;
    int32_t wheelPhase;
    Vector3 ankleTargets[2];
    Vector3 rigPosition;
    Vector3i rigRotation;
    int32_t handlebarYaw;
    int32_t pedalPhase;
    float rigOffset;
    float playbackRate;
    float targetPlaybackRate;
    float playbackRateStep;
    int32_t groundPitch;
    int32_t leanAngle;
    Vector3i savedRotation;
    int32_t retained7c;
    Vector3 savedPosition;
    Vector3 savedModelPosition;
    Vector3s savedModelRotation;
    int16_t mountYaw;
    int16_t mountRoll;
    int16_t retaineda2;
    uint32_t savedCameraState;
    uint8_t savedControlMode;
    SHEN_BYTE retaineda9[3];
    float dismountFrame;
};

extern VehicleRiderGlobals g_vehicleRiderGlobals;
extern uint8_t g_bicycleControlFlags[12];
extern int32_t g_vehicleCoastState;
extern float g_vehicleCoastSpeed;
extern int32_t g_vehicleMountAnimationActive;
extern int32_t g_vehicleStayMountedOnStop;

#if defined(SHENMUE_S1_SHC)
int32_t BuildMOTNNodeWorldTransforms(Mt5Object *root, const Vector3 *translation, const Vector3i *rotation, SHEN_CREF(Vector3) offset, float pitch);
#else
int32_t BuildMOTNNodeWorldTransforms(Mt5Object *root, SHEN_CREF(Vector3) translation, SHEN_CREF(Vector3i) rotation, SHEN_CREF(Vector3) offset, float pitch);
int32_t VEHI_BuildRig(Mt5Object *root, const Vector3 *translation, const Vector3i *rotation, Vector3 offset, float pitch) ;
#endif
void VEHI_ApplyRigTargets(int32_t rotationX, int32_t rotationY, int32_t rotationZ, int32_t pedalPhase, int32_t handlebarYaw,
    float offset) ;
void Recursive_TranslateScaleRotate(const Mt5Object *node);
void Recursive_TranslateScaleRotate_LocalToWorld(const Mt5Object *node, Vector3 *output);
int32_t FBGG_CaptureModelNodePositions(Mt5Object *model, BicycleWork *work);
int32_t VEHI_GetModelRideMode(Mt5Object *model);
int32_t VEHI_IsRyoWalking();
void VEHI_SetHandlebarYaw(Mt5Object *model, int32_t yaw);
void VEHI_SetPedalPhase(Mt5Object *model, int32_t phase);
int32_t VEHI_GetPedalPhase(Mt5Object *model);
void VEHI_UpdateWheelPhase(Mt5Object *model, float diameter, float step) ;
void VEHI_UpdateRollPhase(Mt5Object *model, int32_t *phase, float diameter, float step);
Vector3 *VEHI_GetAnkleTarget(int32_t side);
uint32_t VEHI_ComputeGroundPitch(const Vector3 *position, int32_t yaw, float nearDistance, float farDistance)
    ;
float VEHI_ApplyModelLift(Character *character, float *offset, float pitch) ;
int32_t VEHI_ProbeMovementAhead(const Vector3 *position, int32_t yaw, float *fraction, int32_t *hitRecord, float distance)
    ;
int32_t VEHI_ProbeCollision(float *fraction, float fromX, float fromZ, float toX, float toZ)
    ;
int32_t VEHI_ProbeRyoCollision(float x, float z, float radius) ;
int32_t VEHI_ProbeForwardCollision(int32_t yaw, float x, float z, float distance)
    ;
int32_t VEHI_PlaceFootTarget(Character *character, int32_t side, int32_t blend, int32_t yaw, float lateral, float height, float forward)
    ;
void VEHI_ApplyLegPose(Character *character, int32_t side, int32_t blend, int32_t yaw, int32_t frame);
void VEHI_BeginRiderControl();
void VEHI_ChangeRiderAttachment(Character *character, BicycleWork *work, int32_t enabled);
void VEHI_ReleaseRider(Character *character, Character *vehicle, BicycleWork *work);
void VEHI_ApplyModelPitch(Character *character, BicycleWork *work, float pitch) ;
float VEHI_UpdateMountPitch(Character *character, int32_t engaging, float frame)
    ;
#else
extern int32_t g_vehicleMountAnimationActive;
extern int32_t g_vehicleStayMountedOnStop;
#endif

int32_t VEHI_TestMapStep(const Vector3 *position, const Vector3 *step);
int32_t VEHI_ConstrainStep(Vector3 *position, int32_t yaw, const Vector2 *center, float step);

int32_t vehiAttachRiderToVehicle(Character *character, Character *rider, int32_t mode);
int32_t vehiDetachRiderFromVehicle(Character *character);
int32_t vehiSetRiderPoseMode(Character *character, int32_t mode);
int32_t vehiStartFollowPathFromScript(Character *character, const Vector2 *path, int32_t count, int32_t stopAtEnd);
int32_t vehiSetMaximumSpeed(Character *character, float speed);
int32_t vehiSetRideMotion(Character *character, int32_t index, uint32_t animation);
int32_t vehiSetDriveState(Character *character, int32_t state, float scale);
int32_t vehiGetDriveState(Character *character);
int32_t vehiSetCenterConstraint(Character *character, int32_t enabled);
void VEHI_Allocate(Character *character);

#if SHENMUE_IS_DEMO
void VEHI_AllocateBicycle(Character *character);
void VEHI_Control(Character *character, VehicleWork *work);
void VEHI_BicycleInteraction(Character *character, BicycleWork *work);
void VEHI_MountBicycle(Character *character, MotionInformationPrefix *motion, BicycleWork *work, InputSlot *input);
void VEHI_DriveBicycle(Character *character, MotionInformationPrefix *motion, BicycleWork *work, InputSlot *input);
void VEHI_Drive(Character *character, MotionInformationPrefix *motion, BicycleWork *work, InputSlot *input);
void VEHI_Dismount(Character *character, MotionInformationPrefix *motion, BicycleWork *work, InputSlot *input);

SHEN_ATTR(gnu::used)
SHEN_INLINE float g_bicycleMountX[141] = {0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f,
    0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f,
    0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f,
    0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f,
    0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.059499398f, 0.060462996f, 0.174384f, 0.51122195f, 1.05451f, 1.78114f,
    2.6724f, 3.71696f, 4.9028096f, 6.22362f, 7.7511697f, 9.38237f, 10.872199f, 11.983899f, 12.5812f, 12.641399f, 12.261f, 11.6247f, 10.924f, 10.2233f, 9.57644f,
    8.96828f, 8.386049f, 7.78781f, 7.12632f, 6.4168096f, 5.69201f, 4.9846797f, 4.32754f, 3.75332f, 3.2947798f, 2.9815f, 2.76948f, 2.60406f, 2.4789398f, 2.389f,
    2.32914f, 2.29424f, 2.2792099f, 2.27893f, 2.2882898f, 2.3021798f, 2.3154998f, 2.32314f, 2.3172898f, 2.29842f, 2.2737799f, 2.2508898f, 2.2321098f, 2.21695f,
    2.2049098f, 2.19551f, 2.1882598f, 2.1826599f, 2.1782298f, 2.17448f, 2.17091f, 2.1670399f, 2.16238f, 2.1564298f, 2.1487098f, 2.1387298f, 2.1276f, 2.1169598f,
    2.1071298f, 2.0983899f, 2.09106f, 2.08544f, 2.0818298f, 2.08053f, 2.0810199f, 2.08243f, 2.08456f, 2.08721f, 2.09016f, 2.09322f, 2.09618f, 2.09883f,
    2.1009798f, 2.1024199f, 2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f,
    2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f, 2.1029499f};
SHEN_ATTR(gnu::used)
SHEN_INLINE float g_bicycleMountY[141] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0014355199f, 0.0696018f, 0.26608098f, 0.58291894f, 1.0115999f, 1.5508399f, 2.1764f, 2.84525f, 3.51926f, 4.2174897f,
    4.96548f, 5.69588f, 6.3121595f, 6.7524996f, 6.99949f, 7.08529f, 7.05645f, 6.94733f, 6.79274f, 6.6151695f, 6.41f, 6.1714497f, 5.8937197f, 5.5710196f,
    5.19695f, 4.78396f, 4.3545f, 3.9310098f, 3.53595f, 3.1917598f, 2.9160998f, 2.68426f, 2.4667099f, 2.26121f, 2.06752f, 1.88541f, 1.7146499f, 1.55501f,
    1.40623f, 1.2681099f, 1.1403899f, 1.0228399f, 0.91524f, 0.817343f, 0.72891796f, 0.649731f, 0.580413f, 0.52104497f, 0.47057098f, 0.427936f, 0.392081f,
    0.361951f, 0.336489f, 0.314638f, 0.295041f, 0.27679598f, 0.25952998f, 0.24287099f, 0.22644699f, 0.20988499f, 0.192813f, 0.17485799f, 0.155648f, 0.136467f,
    0.11881f, 0.102616996f, 0.0878265f, 0.07437959f, 0.0622161f, 0.051276f, 0.0414994f, 0.032826398f, 0.025196899f, 0.018550899f, 0.012828699f, 0.007970019f,
    0.0039150896f, 0.000603858f, -0.00202355f, -0.00402716f, -0.0054669296f, -0.00640282f, -0.0068947896f, -0.0070028096f, -0.00678687f, -0.0063068797f,
    -0.00562282f, -0.00479467f, -0.0038824198f, -0.0029459898f, -0.00204535f, -0.00124044f, -0.000591281f, -0.00015779599f, 0.0f};
SHEN_ATTR(gnu::used)
SHEN_INLINE float g_bicycleMountZ[141] = {-8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f,
    -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f,
    -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f, -8.9787f,
    -8.9787f, -8.88861f, -8.79906f, -8.709999f, -8.62134f, -8.533019f, -8.44496f, -8.3570795f, -8.26934f, -8.302219f, -8.379939f, -8.46456f, -8.49795f,
    -8.436279f, -8.2218895f, -7.7760096f, -7.0393496f, -5.87063f, -4.13832f, -1.8769499f, 0.773901f, 3.6075199f, 6.3186097f, 8.69403f, 10.545799f, 11.9023f,
    12.9449f, 13.742299f, 14.3853f, 14.933999f, 15.4272995f, 15.905999f, 16.357698f, 16.761799f, 17.1036f, 17.3823f, 17.597399f, 17.759699f, 17.886398f,
    17.9947f, 18.098999f, 18.202099f, 18.303799f, 18.4037f, 18.5017f, 18.597599f, 18.691f, 18.781898f, 18.8699f, 18.954899f, 19.036598f, 19.114698f, 19.189098f,
    19.259499f, 19.327799f, 19.3958f, 19.4635f, 19.5308f, 19.597399f, 19.663399f, 19.728498f, 19.792799f, 19.8559f, 19.917898f, 19.9786f, 20.037899f,
    20.095598f, 20.1517f, 20.206099f, 20.2585f, 20.308899f, 20.357199f, 20.4033f, 20.4469f, 20.488098f, 20.5267f, 20.5626f, 20.595598f, 20.6257f, 20.652699f,
    20.676498f, 20.6969f, 20.7139f, 20.7274f, 20.7372f, 20.743198f, 20.7468f, 20.749498f, 20.751598f, 20.7529f, 20.753698f, 20.753899f, 20.753698f, 20.753199f,
    20.752298f, 20.751299f, 20.750198f, 20.748999f, 20.747799f, 20.7468f, 20.745998f, 20.7454f, 20.7452f};
SHEN_ATTR(gnu::used)
SHEN_INLINE float g_bicycleMountPitch[141] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0118055f, 0.33066398f, 1.2150999f, 2.54049f, 4.1573f, 5.916f, 7.66706f, 9.26092f, 10.575899f, 11.736799f,
    12.8967f, 14.036799f, 15.120399f, 16.1108f, 16.971298f, 17.6652f, 18.1556f, 18.405998f, 18.401798f, 18.1913f, 17.831799f, 17.380999f, 16.8961f, 16.4217f,
    15.9085f, 15.301399f, 14.6226f, 13.904499f, 13.1796f, 12.480599f, 11.8334f, 11.2056f, 10.5595f, 9.89839f, 9.228939f, 8.55785f, 7.8918f, 7.2374997f,
    6.6016297f, 5.9908795f, 5.4119496f, 4.8715096f, 4.37626f, 3.9329f, 3.54048f, 3.1913998f, 2.8823998f, 2.61018f, 2.37148f, 2.16301f, 1.9814999f, 1.8236499f,
    1.6861999f, 1.5658599f, 1.4593599f, 1.3634f, 1.27472f, 1.19004f, 1.1060699f, 1.0195299f, 0.927152f, 0.82704896f, 0.726622f, 0.63346595f, 0.54788f,
    0.46956098f, 0.398208f, 0.333517f, 0.275187f, 0.222914f, 0.176397f, 0.13533199f, 0.099417195f, 0.068350196f, 0.041828196f, 0.0195488f, 0.0012095999f,
    -0.0134922f, -0.024858698f, -0.033192597f, -0.0387965f, -0.041972797f, -0.043024097f, -0.042252798f, -0.0399616f, -0.036452796f, -0.032029f, -0.026992599f,
    -0.0216465f, -0.0162929f, -0.0112342f, -0.00677291f, -0.0032118498f, -0.00085329096f, 0.0f};
SHEN_ATTR(gnu::used)
SHEN_INLINE float g_bicycleMountYaw[141] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0019775098f, -0.411844f, -1.6653899f, -3.7795398f, -6.77934f, -10.689799f, -15.536099f, -21.343199f, -28.1845f,
    -36.623596f, -47.0538f, -58.917698f, -71.54839f, -84.279396f, -96.443695f, -107.375f, -116.57f, -123.839f, -129.72299f, -134.48799f, -138.491f, -142.092f,
    -145.65099f, -149.46199f, -153.476f, -157.52899f, -161.46199f, -165.114f, -168.32199f, -170.92699f, -172.799f, -174.176f, -175.334f, -176.305f, -177.10799f,
    -177.76299f, -178.29099f, -178.71199f, -179.04599f, -179.314f, -179.536f, -179.73299f, -179.924f, -180.129f, -180.36699f, -180.60199f, -180.79199f,
    -180.941f, -181.05199f, -181.12999f, -181.17699f, -181.19899f, -181.2f, -181.18599f, -181.161f, -181.12799f, -181.08899f, -181.047f, -181.002f, -180.959f,
    -180.918f, -180.881f, -180.85199f, -180.821f, -180.777f, -180.724f, -180.66199f, -180.59499f, -180.523f, -180.44899f, -180.375f, -180.303f, -180.234f,
    -180.17f, -180.114f, -180.06699f, -180.03099f, -180.008f, -179.99399f, -179.984f, -179.976f, -179.971f, -179.96799f, -179.967f, -179.967f, -179.96999f,
    -179.97299f, -179.97699f, -179.98099f, -179.986f, -179.98999f, -179.99399f, -179.997f, -179.999f, -180.0f};
SHEN_ATTR(gnu::used)
SHEN_INLINE float g_bicycleMountRoll[141] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0196024f, 0.501306f, 1.82662f, 3.7886398f, 6.1390696f, 8.6296f, 11.011999f, 13.0378f, 14.4943f, 15.470799f,
    16.136f, 16.572199f, 16.854599f, 17.0586f, 17.2594f, 17.5322f, 17.9495f, 18.5012f, 19.1386f, 19.812899f, 20.475498f, 21.077599f, 21.5705f, 21.9065f,
    22.088099f, 22.1423f, 22.096199f, 21.9767f, 21.8107f, 21.625198f, 21.447199f, 21.297998f, 21.1745f, 21.0677f, 20.9686f, 20.8681f, 20.757f, 20.6264f,
    20.467098f, 20.269999f, 20.026f, 19.726198f, 19.3613f, 18.922298f, 18.4002f, 17.785799f, 17.0779f, 16.2895f, 15.4332f, 14.521799f, 13.5678f, 12.583699f,
    11.582299f, 10.576099f, 9.57776f, 8.599819f, 7.6549296f, 6.7556996f, 5.9147196f, 5.14461f, 4.4579797f, 3.8661098f, 3.3469f, 2.8747299f, 2.4475198f,
    2.06315f, 1.71953f, 1.4145399f, 1.1460699f, 0.912007f, 0.71024996f, 0.538686f, 0.395205f, 0.277699f, 0.184058f, 0.11217199f, 0.0599329f, 0.025230398f,
    0.0059561897f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
SHEN_ATTR(gnu::used)
SHEN_INLINE float g_bicycleFootCurveLeft[75] = {-0.06638499f, -0.36390498f, -0.19710799f, -0.053108f, -0.32751498f,
    -0.157687f, -0.042485997f, -0.294763f, -0.12614799f, -0.033988997f, -0.26528698f, -0.10091899f, -0.027190998f, -0.238758f, -0.080734f, -0.021752998f,
    -0.214883f, -0.064587f, -0.017401999f, -0.19339399f, -0.051668f, -0.013920999f, -0.174055f, -0.041334998f, -0.011138f, -0.156649f, -0.033067998f,
    -0.008909999f, -0.140985f, -0.026454f, -0.007128f, -0.126886f, -0.021163998f, -0.005703f, -0.114198f, -0.016931f, -0.004562f, -0.102777995f, -0.013545f,
    -0.0036499999f, -0.092499994f, -0.010836f, -0.0029199999f, -0.08324999f, -0.008668999f, -0.0023369999f, -0.074925f, -0.006935f, -0.0018689999f, -0.067433f,
    -0.0055469996f, -0.0021249999f, -0.063117f, -0.004725f, -0.00326f, -0.06285f, -0.0044969996f, -0.0041679996f, -0.062638f, -0.0043189996f, -0.0048939995f,
    -0.062468f, -0.004179f, -0.0054749995f, -0.062333f, -0.0040709996f, -0.005939f, -0.062223997f, -0.0039859996f, -0.0063099996f, -0.062138f, -0.0039199996f,
    -0.0066059995f, -0.062069f, -0.0038679999f};
SHEN_ATTR(gnu::used)
SHEN_INLINE float g_bicycleFootCurveRight[75] = {0.0645f, -0.40106797f, 0.220736f, 0.051599998f, -0.360961f, 0.176589f,
    0.041279998f, -0.32486498f, 0.141271f, 0.033024f, -0.29237798f, 0.11301699f, 0.026418999f, -0.26314098f, 0.090413f, 0.021135999f, -0.23682699f, 0.072331f,
    0.016908f, -0.21314399f, 0.057864f, 0.013525999f, -0.191829f, 0.046292f, 0.0108199995f, -0.17264599f, 0.037033997f, 0.008656f, -0.15538199f, 0.029626999f,
    0.0069259997f, -0.13984299f, 0.023701f, 0.00554f, -0.12585899f, 0.018961f, 0.004433f, -0.113272995f, 0.015168999f, 0.0035469998f, -0.101946f, 0.012134f,
    0.002837f, -0.091750994f, 0.009706999f, 0.0022689998f, -0.082576f, 0.007766f, 0.001815f, -0.074319f, 0.0062129996f, 0.001452f, -0.066887f, 0.004969f,
    0.002445f, -0.065289f, 0.003323f, 0.003481f, -0.064845994f, 0.00189f, 0.0043149996f, -0.06449299f, 0.00074499997f, 0.004986f, -0.06421299f, -0.00016699999f,
    0.005525f, -0.063989f, -0.00089499995f, 0.005959f, -0.063811f, -0.001476f, 0.0063079996f, -0.063668f, -0.001939f};
SHEN_ATTR(gnu::used)
SHEN_INLINE float g_vehicleSteeringCurve[18] = {0.0f, 0.13888887f, 0.24305552f, 0.34722215f, 0.45138884f, 0.55555546f,
    0.0f, 0.030864194f, 0.07716048f, 0.123456776f, 0.18518515f, 0.24691355f, 0.016666666f, 0.016666666f, 0.008333333f, 0.016666666f, 0.0016666666f,
    0.0006666666f};
#else
void VEHI_Control(Character *character, VehicleWork *work);
float vehiGetGauge();
int32_t vehiSetGaugeDecayTier(Character *character, uint32_t tier);
int32_t vehiGetLienTransform(Character *character, Vector3 *position, Vector3i *rotation);
int32_t vehiRequestRideExit(Character *character);
int32_t vehiGetRoadEdgePosition(Character *character, Vector3 *position);
int32_t vehiGetRoadEdgeContact(Character *character);
int32_t vehiGetShadowTransform(Character *character, Vector3 *position, Vector3i *rotation);
#endif

#endif

#endif
