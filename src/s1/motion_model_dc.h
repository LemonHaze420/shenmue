#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_MODEL_DC_HPP)
#define SHENMUE_S1_MOTION_MODEL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/motion_dc.h"
#else
#include "s1/task/char_retail_dc.h"
#endif

struct MotionModelNodeBinding {
    int32_t motionNode;
    int32_t modelNode;
};
extern const MotionModelNodeBinding kMotionModelNodeBindings[28];
void MOTN_ClearModelTransforms(Mt5Object *model);
#if SHENMUE_IS_DEMO
void MOTI_BindModelPose(MotionInformationPrefix *motion, Mt5Object *model);
void MOTI_PublishModelPose(MotionInformationPrefix *motion, Mt5Object *model);
#else
void MOTI_BindModelPose(MotionInformationWork *motion, Mt5Object *model);
void MOTI_PublishModelPose(MotionInformationWork *motion, Mt5Object *model);
void MOTI_PublishReflectedModelPose(MotionInformationWork *motion, Mt5Object *model);
void MOTI_SetMotionFlags(MotionInformationWork *motion, uint32_t flags);
void MOTM_GetModelNodePosition(Character *character, int32_t nodeId, Vector3 *position);
#endif

extern Matrix4x4 *g_motionReflectionMatrices;
#define MOTION_MIRROR_MATRICES ((shen_name)(SHEN_NAME4('M', 'I', 'R', 'M')))
void MOTN_SetReflectionAllocation(int32_t enabled);
#if SHENMUE_IS_S1
void MOTI_BindReflectedModelPose(MotionInformationWork *motion, Mt5Object *model);
#endif
#if SHENMUE_IS_DEMO
void MOTM_AccumulateModelNodePosition(Mt5Object *model, int32_t nodeId, Vector3 *position);
void MOTM_GetModelNodePosition(Character *character, int32_t nodeId, Vector3 *position);
void MOTI_BindReflectedModelPose(MotionInformationPrefix *motion, Mt5Object *model);
void MOTI_PublishReflectedModelPose(MotionInformationPrefix *motion, Mt5Object *model);
void MOTI_SetMotionFlags(MotionInformationPrefix *motion, uint32_t flags);

#endif

#endif

#endif
