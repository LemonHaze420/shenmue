#include "s1/motion_secondary_pose_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_fcv_dc.h"
#include "s1/motion_ik_dc.h"
#include "s1/task/char_dc.h"
#if SHENMUE_IS_S1
#include "s1/motion_manager_dc.h"
#endif

Matrix4x4 g_motnSecondaryAnchorFrame;
#if SHENMUE_IS_DEMO
Vector3 g_motnSecondaryRootDisplacement;

void MOTN_EvaluateSecondaryFCVPose(float frame, MotionNodeRuntime *nodes) {
    g_motnSecondaryRootDisplacement.x = g_motnSecondaryRootDisplacement.y = g_motnSecondaryRootDisplacement.z = 0.0f;
    g_pMotion->sourceNodes = nullptr;
    MOTN_ReadNodePosition(frame, nodes);
#if defined(SHENMUE_S1_SHC)
    MOTN_EvaluateSecondaryFCVHierarchy(nodes, frame, 0);
#else
    MOTN_EvaluateSecondaryFCVHierarchy(frame, nodes, 0);
#endif
}

#endif

#if defined(SHENMUE_S1_SHC)
#define FCV_TRANSLATE Matrix4x4_preTranslate
#define FCV_STORE Matrix4x4_StoreCurrentPairs
#define FCV_SAMPLE(node, frame) MOTN_SampleSecondaryNodeRotation(node, frame)
#else
#define FCV_TRANSLATE(x, y, z) njTranslate(nullptr, x, y, z)
#define FCV_STORE GetMatrix
#define FCV_SAMPLE(node, frame) MOTN_SampleSecondaryNodeRotation(frame, node)
#endif

#if defined(SHENMUE_S1_SHC)
void MOTN_EvaluateSecondaryFCVHierarchy(MotionNodeRuntime *node, float frame, int32_t publish) {
    int32_t child;
#define FCV_MOTION g_pMotion
#define FCV_SECONDARY_ID ((uint16_t)g_pMotion->secondaryNodeId)
#else
void MOTN_EvaluateSecondaryFCVHierarchy(float frame, MotionNodeRuntime *node, int32_t publish) {
    int32_t child;
#if SHENMUE_IS_DEMO
    MotionInformationPrefix *motion = g_pMotion;
#else
    MotionInformationWork *motion = g_pMotion;
#endif
#define FCV_MOTION motion
#define FCV_SECONDARY_ID (motion->secondaryNodeId)
#endif
    if (node->nodeId == FCV_SECONDARY_ID) {
        publish = 1;
        GetMatrix(&g_motnSecondaryAnchorFrame);
        FCV_MOTION->sourceNodes = node;
    }
    if ((int8_t)node->MNR_U_U bindFlags & 1)
        Matrix4x4_Push(nullptr);
    child = 0;
    switch (node->templateParentOrMode) {
    case 6:
        FCV_SAMPLE(node, frame);
        if ((uint16_t)FCV_MOTION->secondaryNodeId < 19)
            child = 1;
        break;
    case 0:
    case 1:
        FCV_SAMPLE(node, frame);
        break;
    case 2:
        FCV_SAMPLE(node, frame);
        Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
        MOTN_SolveSecondaryFCVBoneChain(node, frame);
#else
        MOTN_SolveSecondaryFCVBoneChain(frame, node);
#endif
        Matrix4x4_Pop(1);
        break;
    case 3:
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_LoadCurrentPairs(node->transform);
#else
        LoadMatrix(node->transform);
#endif
        break;
    case 4:
        FCV_TRANSLATE(node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
        if (node->flags) {
#if defined(SHENMUE_S1_SHC)
            float translation[3];
            GetTranslation((Vector3 *)translation);
            UnitCurrentMatrix();
            Matrix4x4_preTranslate(translation[0], translation[1], translation[2]);
#else
            Vector3 translation;
            njGetTranslation(nullptr, &translation);
            njUnitMatrix(nullptr);
            njTranslate(nullptr, translation.x, translation.y, translation.z);
#endif
        }
        break;
    case 5:
        break;
    }
    if (publish) {
        FCV_STORE(node->transform);
        node->MNR_U_U bindFlags |= 2U;
    }
#if SHENMUE_IS_DEMO
    for (; child < node->childCount; ++child) {
#else
    for (; child < (int8_t)node->childCount; ++child) {
#endif
        if (node->children[child]->nodeId == FCV_SECONDARY_ID) {
            FCV_STORE(node->transform);
            node->MNR_U_U bindFlags |= 2U;
        }
#if defined(SHENMUE_S1_SHC)
        MOTN_EvaluateSecondaryFCVHierarchy(node->children[child], frame, publish);
#else
        MOTN_EvaluateSecondaryFCVHierarchy(frame, node->children[child], publish);
#endif
    }
    if ((int8_t)node->MNR_U_U bindFlags & 1)
        Matrix4x4_Pop(1);
}

#undef FCV_MOTION
#undef FCV_SECONDARY_ID

#if defined(SHENMUE_S1_SHC)

#pragma inline(MOTN_TranslateNodePosition)
static void MOTN_TranslateNodePosition(const Vector3 *position) {
    Matrix4x4_preTranslate(position->x, position->y, position->z);
}

#pragma inline(MOTN_RotateNodeEuler)
static void MOTN_RotateNodeEuler(const Vector3s *rotation) {
    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
}
#endif

#if defined(SHENMUE_S1_SHC)
void MOTN_SampleSecondaryNodeRotation(MotionNodeRuntime *node, float frame) {
    MOTN_ReadNodeRotation(frame, node);
    MOTN_TranslateNodePosition(&node->effectorPosition);
    MOTN_RotateNodeEuler(&node->bindEuler);
}
#else
void MOTN_SampleSecondaryNodeRotation(float frame, MotionNodeRuntime *node) {
    MOTN_ReadNodeRotation(frame, node);
    njTranslate(nullptr, node->effectorPosition.x, node->effectorPosition.y, node->effectorPosition.z);
    Matrix4x4_SetViewMatrixFromEuler(node->bindEuler.x, node->bindEuler.y, node->bindEuler.z);
}
#endif

#if defined(SHENMUE_S1_SHC)
void MOTN_SolveSecondaryFCVBoneChain(MotionNodeRuntime *node, float frame) {
#else
void MOTN_SolveSecondaryFCVBoneChain(float frame, MotionNodeRuntime *node) {
#endif
    MotionNodeRuntime *chain[2];
    Matrix4x4 transform;
#if defined(SHENMUE_S1_SHC)
    float local[3];
    float sine;
    float cosine;
#define FCV_LOCAL ((Vector3 *)local)
#define FCV_SINE sine
#define FCV_COSINE cosine
#else
    Vector3 local;
    Vector2 angle;
#define FCV_LOCAL (&local)
#define FCV_SINE angle.x
#define FCV_COSINE angle.y
#endif
    MotionNodeRuntime *target;
    float distance = 0.0f;
#if defined(SHENMUE_S1_SHC)
    switch ((int8_t)node->flipFlags) {
    case 1:
#else
    if (((int8_t)(node->flipFlags)) == 1) {
#endif
        chain[0] = node->children[0];
        target = chain[0]->children[0];
        MOTN_ReadNodePosition(frame, target);
        if (target->translationKeys) {
            FCV_TRANSLATE(chain[0]->bindPosition->x, chain[0]->bindPosition->y, chain[0]->bindPosition->z);
            GetMatrix(&transform);
#if defined(SHENMUE_S1_SHC)
            local[0] = target->effectorPosition.x;
            local[1] = target->effectorPosition.y;
            local[2] = target->effectorPosition.z;
#else
            local.x = target->effectorPosition.x;
            local.y = target->effectorPosition.y;
            local.z = target->effectorPosition.z;
#endif
            WorldToMatrixLocalPoint(&transform, FCV_LOCAL);
            Matrix4x4_RotateZY(FCV_LOCAL);
        } else {
            FCV_SAMPLE(chain[0], frame);
        }
        FCV_STORE(chain[0]->transform);
#if defined(SHENMUE_S1_SHC)
        break;
    case 2:
#else
    } else if (((int8_t)(node->flipFlags)) == 2) {
#endif
        chain[0] = node->children[0];
        chain[1] = chain[0]->children[0];
        target = chain[1]->children[0];
        MOTN_ReadNodePosition(frame, target);
        if (target->translationKeys) {
            FCV_TRANSLATE(chain[0]->bindPosition->x, chain[0]->bindPosition->y, chain[0]->bindPosition->z);
            GetMatrix(&transform);
#if defined(SHENMUE_S1_SHC)
            local[0] = target->effectorPosition.x;
            local[1] = target->effectorPosition.y;
            local[2] = target->effectorPosition.z;
#else
            local.x = target->effectorPosition.x;
            local.y = target->effectorPosition.y;
            local.z = target->effectorPosition.z;
#endif
            WorldToMatrixLocalPoint(&transform, FCV_LOCAL);
            distance = Vector3_CalcMagnitude(FCV_LOCAL);
            Matrix4x4_RotateZY(FCV_LOCAL);
            MOTN_CalculateJointSinCos(chain[1]->bindPosition->x, distance, target->bindPosition->x, (int8_t)chain[1]->flipFlags, &FCV_SINE, &FCV_COSINE);
            RotateZSinCos(FCV_SINE, FCV_COSINE);
        } else {
            FCV_SAMPLE(chain[0], frame);
        }
        FCV_STORE(chain[0]->transform);
        if (target->translationKeys) {
            FCV_TRANSLATE(chain[1]->bindPosition->x, chain[1]->bindPosition->y, chain[1]->bindPosition->z);
            MOTN_CalculateJointSinCos(chain[1]->bindPosition->x, target->bindPosition->x, distance, 1 - (int8_t)chain[1]->flipFlags, &FCV_SINE, &FCV_COSINE);
            RotateZSinCos(FCV_SINE, -FCV_COSINE);
        } else {
            FCV_SAMPLE(chain[1], frame);
        }
        FCV_STORE(chain[1]->transform);
    }
#undef FCV_LOCAL
#undef FCV_SINE
#undef FCV_COSINE
}

#if SHENMUE_IS_DEMO && !defined(SHENMUE_S1_SHC)
void MOTN_NoOp_9(void) {
}
#endif

#endif
