#include "shenmue_dc.h"
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#define MOTN_UPDATE_EVALUATORS
#endif
#include "s1/motion_update_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/initialization_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/motf_dc.h"

uint32_t g_motnIgnoreArmIK = 0;
int32_t g_currentMotionUpdateMode = 0;
uint32_t g_motionSoundEnabled = 1;
int32_t g_motnRightKneeValid = 0;
int32_t g_motnRightAnkleValid = 0;
int32_t g_motnLeftKneeValid = 0;
int32_t g_motnLeftAnkleValid = 0;
Vector3 g_motnRightKnee = SHEN_ZERO;
Vector3 g_motnRightAnkle = SHEN_ZERO;
Vector3 g_motnLeftKnee = SHEN_ZERO;
Vector3 g_motnLeftAnkle = SHEN_ZERO;

void AddFloatToIntArray(MotionNodeRuntime *node, const Vector3 *offset) {
    int32_t child;
#if defined(SHENMUE_S1_SHC)
    ((float (*)[4])node->transform)[3][0] += offset->x;
    ((float (*)[4])node->transform)[3][1] += offset->y;
    ((float (*)[4])node->transform)[3][2] += offset->z;
#else
    node->transform->rows[3].x += offset->x;
    node->transform->rows[3].y += offset->y;
    node->transform->rows[3].z += offset->z;
#endif
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        AddFloatToIntArray(node->children[child], offset);
}

void ApplyBoneTransformRecursive(MotionNodeRuntime *node, const Matrix4x4 *matrix) {
    int32_t child;
    Matrix4x4_Push(nullptr);
    LoadMatrix(matrix);
    Matrix4x4_Multiply(node->transform);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_StoreCurrentPairs(node->transform);
#else
    GetMatrix(node->transform);
#endif
    Matrix4x4_Pop(1);
    for (child = 0; child < ((int8_t)(node->childCount)); ++child)
        ApplyBoneTransformRecursive(node->children[child], matrix);
}

#if !defined(MOTN_UPDATE_EVALUATORS)
#include "s1/motion_update_retail_dc.inc"
#endif

#endif
