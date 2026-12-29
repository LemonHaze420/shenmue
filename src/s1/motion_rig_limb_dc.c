#include "s1/motion_ik_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"

#if defined(SHENMUE_S1_SHC)
void MOTN_NoOp_9(void) {
}
#endif

void MOTN_CaptureLimbTwist(MotionNodeRuntime *node) {
    Vector3 position;
    Matrix4x4 frame;
    Vector3i rotation;
    MotionNodeRuntime *const child = node->children[0];
    MotionNodeRuntime *const target = child->children[0]->children[0];
    position = target->effectorPosition;
    WorldToMatrixLocalPoint(&g_motnBoneFrame, &position);
    Matrix4x4_Push(nullptr);

    GetMatrix(&frame);
    LoadMatrix(&g_motnBoneFrame);
    njTranslate(nullptr, child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);
    Matrix4x4_RotateZY(&position);
    Matrix4x4_Invert(nullptr);
    Matrix4x4_Multiply(&frame);
    GetMatrix(&frame);

    Matrix4x4_ExtractEulerAngles(&frame, &rotation);
    Matrix4x4_Pop(1);
    g_motnBoneTwistAngle = rotation.x;
}

void MOTN_SolveBoneTransform(MotionNodeRuntime *node) {
    float distance;
    Vector2 angle;
    MotionNodeRuntime *const child = node->children[0];
    MotionNodeRuntime *const grandchild = child->children[0];
    MotionNodeRuntime *const target = grandchild->children[0];

    if (target->translationKeys) {
        Matrix4x4 frame;
        Vector3 position;
        njTranslate(nullptr, child->bindPosition->x, child->bindPosition->y, child->bindPosition->z);

        GetMatrix(&frame);
        position = target->effectorPosition;
        WorldToMatrixLocalPoint(&frame, &position);
        distance = Vector3_CalcMagnitude(&position);
        Matrix4x4_RotateZY(&position);
        if (node->nodeId == 8 || node->nodeId == 14)
            MOTN_CaptureLimbTwist(node);
        MOTN_CalculateJointSinCos(child->children[0]->bindPosition->x, distance, target->bindPosition->x, grandchild->flipFlags, &angle.x, &angle.y);
        RotateZSinCos(angle.x, angle.y);
    } else {
        MOTN_TranslateRotateNode(child);
    }
    GetMatrix(child->transform);
    if (target->translationKeys) {
        njTranslate(nullptr, grandchild->bindPosition->x, grandchild->bindPosition->y, grandchild->bindPosition->z);
        MOTN_CalculateJointSinCos(grandchild->bindPosition->x, target->bindPosition->x, distance, 1 - grandchild->flipFlags, &angle.x, &angle.y);
        RotateZSinCos(angle.x, -angle.y);
    } else {
        MOTN_TranslateRotateNode(grandchild);
    }
    GetMatrix(grandchild->transform);
}

#endif
