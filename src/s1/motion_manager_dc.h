#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_MANAGER_DC_HPP)
#define SHENMUE_S1_MOTION_MANAGER_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
extern const shen_name kRyoMotionModels[6];

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/motion_dc.h"
#include "s1/task/char_dc.h"

void MOTM_SetChannelState(Character *character, int32_t index, int32_t value, int32_t mode);
void MOTM_GetLocalNodePosition(Character *character, int32_t nodeId, Vector3 *position);

extern uint32_t g_motnIsRyo;

void MOTM_Reinitialize(Character *character);
void MOTM_Allocate(Character *character, int32_t commonMotion);
void MOTM_Callback(Character *character, void *payload);
void MOTM_Cleanup(Character *character, void *payload);
void MOTM_DrawFigure(Character *character);
void MOTM_DrawShadow(Character *character);
void MOTM_UpdateChannels(Character *character);
uint32_t MOTM_IsBudgeted(Character *character);
void MOTM_SetBudgeted(Character *character, int32_t enabled);
int32_t MOTI_EstimateLookPointFrames(MotionInformationPrefix *motion);
uint32_t MOTI_SelectLookPointAnimation(MotionInformationPrefix *motion, const Vector3 *target, int32_t upperBody);
void MOTI_StopLookPointMotion(MotionInformationPrefix *motion);
void CHAR_AddAccumulatedDisplacement(Character *character, const Vector3 *displacement);
void CHAR_SetWorldDisplacement(Character *character, const Vector3 *displacement);
void CLMD_ApplyMotionPose(Mt5Object *model, Character *character);
void OSAG_UpdatePose(Mt5Object *model, Character *character);
void DrawProjectedMotionShadow(const Vector3 *position, Mt5Object *model, Mt5Object *shadowModel, Character *character, float height, float opacity);

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"

void MOTM_SetChannelState(Character *character, int32_t index, int32_t value, int32_t mode);
void MOTM_GetLocalNodePosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTM_Allocate(Character *character, int32_t commonMotion);
void MOTM_Callback(Character *character, void *payload);
void MOTM_Cleanup(Character *character, void *payload);
void MOTM_DrawFigure(Character *character);
void MOTM_DrawHuman(void *model, float opacity);
void MOTM_DrawShadow(Character *character);
void MBST_PrepareMotionManagerCleanup(Task *task, MotionManagerWork *work);
extern MotionInformationWork *g_pMotion;
extern MotionCubicSequenceScratch *g_motnCubicScratch;
extern uint32_t g_motnBasePoseOnly;
extern uint32_t g_motnIsRyo;
extern float g_motnClipAngle;
extern char g_currentCharacterName[5];
void ManageMotionAnimations(Character *character);
int32_t MOTI_Update(MotionInformationWork *motion);
void MOTM_UpdateChannels(Character *character);
void MOTM_BuildSourceNodeTransform(Character *character, int32_t nodeId, Matrix4x4 *matrix);
void CLMD_ApplyMotionPose(Mt5Object *model, Character *character);
void OSAG_UpdatePose(Mt5Object *model, Character *character);
void DrawProjectedMotionShadow(const Vector3 *position, Mt5Object *model, Mt5Object *shadowModel, Character *character, float height, float direction);
void MOTM_FindModelNodeTransform(Mt5Object *model, int32_t nodeId, Matrix4x4 *matrix);

void SetupTransformMatrixForMotionTask(
    Character *character, int32_t anchorNode, Character *source, int32_t sourceNode, const Vector3 *translation, const Vector3i *rotation);

#endif

#endif
