#if !defined(__cplusplus) && !defined(SHENMUE_S1_EVENT_CAMERA_DC_HPP)
#define SHENMUE_S1_EVENT_CAMERA_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum { kCameraSequenceCoefficientCount = 400 };
SHEN_INLINE constexpr float kCameraSequenceFixedPerDegree = 182.04443f;
enum { ASF_USE_ZANGLE_ANIMATION = 0x20U };
enum { ASF_USE_FOV_ANIMATION = 0x40U };
enum { ASF_UNIT_COEFFICIENT_1 = 0x80U };
enum { ASF_UNIT_COEFFICIENT_2 = 0x100U };
enum { ASF_USE_OBJECT_POS_ROT_1 = 0x200U };
enum { ASF_INVERT_OBJECT_ROT_1 = 0x400U };
enum { ASF_USE_OBJECT_EULER_ROT_1 = 0x800U };
enum { ASF_USE_ALT_ROT_LOGIC_1 = 0x1000U };
enum { ASF_USE_OBJECT_POS_ROT_2 = 0x2000U };
enum { ASF_INVERT_OBJECT_ROT_2 = 0x4000U };
enum { ASF_USE_OBJECT_EULER_ROT_2 = 0x8000U };
enum { ASF_USE_ALT_ROT_LOGIC_2 = 0x10000U };
enum { ASF_SWAP_XZ_AND_ROT_Y_1 = 0x20000U };
enum { ASF_SWAP_XZ_AND_ROT_Y_2 = 0x40000U };
enum { ASF_USE_MOST_SIGNIFICANT_ROT_1 = 0x80000U };
enum { ASF_USE_MOST_SIGNIFICANT_ROT_2 = 0x100000U };
enum { ASF_USE_CURRENT_POSITION_1 = 0x200000U };
enum { ASF_USE_CURRENT_POSITION_2 = 0x400000U };
enum { ASF_USE_ZANGLE_MODIFIER = 0x800000U };
enum { ASF_USE_CURRENT_PERSPECTIVE = 0x1000000U };
enum { ASF_DISABLE_OBJECT_POS_Y_1 = 0x2000000U };
enum { ASF_DISABLE_OBJECT_POS_Y_2 = 0x4000000U };

struct ScriptAuthorCameraChannel {
    int32_t keyCount;
    float times[2];
    float values[2];
    float slopes[2];
};
struct ScriptAuthorCameraSequence {
    uint32_t flags;
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    ScriptAuthorCameraChannel eyeX, eyeY, eyeZ;
    ScriptAuthorCameraChannel targetX, targetY, targetZ;
    ScriptAuthorCameraChannel roll, fov;
#else
    ScriptAuthorCameraChannel channels[8];
#endif
};




#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <stdbool.h>
#include <stdint.h>
#include "common/types_dc.h"
#include "common/math_dc.h"
#include "s1/task/telm_dc.h"

SHEN_INLINE constexpr shen_name MAPINFO_ECAM = SHEN_NAME4('E', 'C', 'A', 'M');
extern void *g_externalEventCameraFile;
extern int32_t g_aseq_do_coli_check;
extern int32_t g_eventCameraSequenceId;
extern uint32_t *g_eventCameraSequenceData;
extern int32_t g_eventCameraFrame;
extern uint32_t g_eventCameraFlags;
extern FcvSplineReader g_eventCameraEyeReaders[3];
extern FcvSplineReader g_eventCameraTargetReaders[3];
extern FcvSplineReader g_eventCameraRollReader;
extern FcvSplineReader g_eventCameraFovReader;
extern float g_eventCameraEyeCoefficients[3][kCameraSequenceCoefficientCount];
extern float g_eventCameraTargetCoefficients[3][kCameraSequenceCoefficientCount];
extern float g_eventCameraRollCoefficients[kCameraSequenceCoefficientCount];
extern float g_eventCameraFovCoefficients[kCameraSequenceCoefficientCount];
extern Character *g_eventCameraEyeOwner;
extern Character *g_eventCameraTargetOwner;
extern int32_t g_eventCameraSequenceActive;
extern Vector3 g_eventCameraAnchors[2];
extern Vector3i g_eventCameraRotations[2];
extern Vector3 g_tmp_seqdata_pos;
extern Vector3i g_tmp_seqdata_rot;
extern int32_t g_eventCameraDebug;
extern ScriptAuthorCameraSequence g_scriptAuthorSequence;
void CAME_BuildScriptAuthorSequence(const uint32_t *parameters);
void ASEQ_SetCollisionCheck(int32_t enabled);
int32_t ASEQ_GetCollisionCheck();
int32_t ASEQ_GetFrameIndex();
int32_t ASEQ_IsCameraActive();
void ASEQ_SetBaseTransform(const Vector3 *position, const Vector3i *rotation);
void ASEQ_GetBaseTransform(Vector3 *position, Vector3i *rotation);
int32_t ASEQ_GetPlayer(Character **character);
void ResetEventCameraFile();
void *FindEventCameraSequence(int32_t index);
void authUpdate(int32_t index, Character *eyeOwner, Character *targetOwner);
void StartAnimatedCamera(void *chunk, Character *eyeOwner, Character *targetOwner);
void InitializeAuthCameraSequence();
void ASEQ_TransformCoordinates(Vector3 *output, float x, float y, float z);
void aseqApplyCamera(Vector3 *eye, Vector3 *target);
void ApplySequenceFlags(Vector3 *eye, Vector3 *target);
void ReadCameraSequenceKeyframes();
void SeekCameraSplineReader(int32_t frame, FcvSplineReader *reader);
void AllocSPLI_ForCamera(int32_t frame);
int32_t ASEQ_IsEventCameraState();

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"
#include "common/types_dc.h"
#include "s1/fcv_dc.h"
#include <stdbool.h>
#include <stdint.h>

SHEN_INLINE constexpr shen_name MAPINFO_ECAM = SHEN_NAME4('E', 'C', 'A', 'M');
SHEN_INLINE constexpr float kCameraSequenceFrameDuration = 0.016666666f;
extern uint32_t g_eventCameraFlags;
extern float g_eventCameraEyeCoefficients[3][kCameraSequenceCoefficientCount];
extern float g_eventCameraTargetCoefficients[3][kCameraSequenceCoefficientCount];
extern float g_eventCameraRollCoefficients[kCameraSequenceCoefficientCount];
extern float g_eventCameraFovCoefficients[kCameraSequenceCoefficientCount];
extern Vector3 g_eventCameraAnchors[2];
extern Vector3i g_eventCameraRotations[2];
extern int32_t g_eventCameraHeldRoll;
extern int32_t g_eventCameraHeldFieldOfView;
extern Vector3 g_eventCameraHeldEye;
extern Vector3 g_eventCameraHeldTarget;
extern FcvSplineReader g_eventCameraEyeReaders[3];
extern FcvSplineReader g_eventCameraTargetReaders[3];
extern FcvSplineReader g_eventCameraRollReader;
extern FcvSplineReader g_eventCameraFovReader;
extern int32_t g_eventCameraFrame;
extern uint8_t g_animatedCameraCollisionCheck;
extern uint8_t g_eventCameraSequenceActive;
extern Vector3 g_tmp_seqdata_pos;
extern Vector3i g_tmp_seqdata_rot;
extern uint32_t *g_eventCameraSequenceData;
extern Character *g_eventCameraEyeOwner;
extern Character *g_eventCameraTargetOwner;
int32_t ASEQ_GetFrameIndex();
int32_t ASEQ_IsEventCameraState();
int32_t ASEQ_IsCameraActive();
void ASEQ_SetBaseTransform(const Vector3 *position, const Vector3i *rotation);
void ASEQ_GetBaseTransform(Vector3 *position, Vector3i *rotation);
void *FindEventCameraSequence(int32_t index);
void authUpdate(int32_t index, Character *eyeOwner, Character *targetOwner);
void InitializeAuthCameraSequence();
void aseqApplyCamera(Vector3 *eye, Vector3 *target);
void ApplySequenceFlags(Vector3 *eye, Vector3 *target);
int32_t CAME_TestCameraPath(float width, const Vector3 *previousEye, const Vector3 *eye);
uint32_t EventCam_Spline_ReadFCVKey(int32_t index, Character *eyeOwner, Character *targetOwner, Character *character);
void ReadCameraSequenceKeyframes();
void SeekCameraSplineReader(int32_t frame, FcvSplineReader *reader);
extern ScriptAuthorCameraSequence g_scriptAuthorSequence;
void AllocSPLI_ForCamera(int32_t frame);
void CAME_BuildScriptAuthorSequence(const uint32_t *parameters);
void StartAnimatedCamera(void *sequence, Character *eyeOwner, Character *targetOwner);

#endif

#endif
