#include "s1/motion_rig_pose_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"

void MOTN_ApplyCatRig(MotionNodeRuntime *nodes) {
    MOTN_ApplyRootTransform(nodes + 0);
    Matrix4x4_Push(nullptr);
    MOTN_ApplyTransformation(nodes + 1);
    MOTN_AdoptNodeTransform(nodes + 2);
    MOTN_TranslateNode(nodes + 3);
    Matrix4x4_Push(nullptr);
    MOTN_TranslateRotateNode(nodes + 4);
    MOTN_BuildBoneTransform(nodes + 5);
    MOTN_PublishNodeState(nodes + 6);
    MOTN_AdoptNodeTransform(nodes + 7);
    MOTN_TranslateNode(nodes + 8);
    MOTN_ApplyAnkleFrame();
    MOTN_TranslateRotateNode(nodes + 9);
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    MOTN_TranslateRotateNode(nodes + 10);
    MOTN_BuildBoneTransform(nodes + 11);
    MOTN_PublishNodeState(nodes + 12);
    MOTN_AdoptNodeTransform(nodes + 13);
    MOTN_TranslateNode(nodes + 14);
    MOTN_ApplyAnkleFrame();
    MOTN_TranslateRotateNode(nodes + 15);
    Matrix4x4_Pop(1);
    MOTN_TranslateRotateNode(nodes + 16);
    MOTN_TranslateRotateNode(nodes + 17);
    MOTN_TranslateRotateNode(nodes + 18);
    Matrix4x4_Pop(1);
    MOTN_ApplyChestTransform(nodes + 19);
    MOTN_AdoptNodeTransform(nodes + 20);
    MOTN_TranslateNode(nodes + 21);
    MOTN_AdjustLookTargets(nodes + 22, 17, 11);
    Matrix4x4_Push(nullptr);
    MOTN_ApplyTransformation(nodes + 22);
    MOTN_AdoptNodeTransform(nodes + 23);
    MOTN_TranslateNode(nodes + 24);
    MOTN_ApplyHeadTransform(nodes + 25);
    MOTN_AdoptNodeTransform(nodes + 26);
    Matrix4x4_Push(nullptr);
    MOTN_TranslateNode(nodes + 27);
    Matrix4x4_Pop(1);
    MOTN_TranslateRotateNode(nodes + 28);
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    MOTN_TranslateRotateNode(nodes + 29);
    MOTN_BuildBoneTransform(nodes + 30);
    MOTN_PublishNodeState(nodes + 31);
    MOTN_AdoptNodeTransform(nodes + 32);
    MOTN_TranslateNode(nodes + 33);
    MOTN_TranslateRotateNode(nodes + 34);
    Matrix4x4_Pop(1);
    MOTN_TranslateRotateNode(nodes + 35);
    MOTN_BuildBoneTransform(nodes + 36);
    MOTN_PublishNodeState(nodes + 37);
    MOTN_AdoptNodeTransform(nodes + 38);
    MOTN_TranslateNode(nodes + 39);
    MOTN_TranslateRotateNode(nodes + 40);
}

void MOTN_ApplyDogRig(MotionNodeRuntime *nodes) {
    MOTN_ApplyRootTransform(nodes + 0);
    Matrix4x4_Push(nullptr);
    MOTN_ApplyTransformation(nodes + 1);
    MOTN_AdoptNodeTransform(nodes + 2);
    MOTN_TranslateNode(nodes + 3);
    Matrix4x4_Push(nullptr);
    MOTN_TranslateRotateNode(nodes + 4);
    MOTN_BuildBoneTransform(nodes + 5);
    MOTN_PublishNodeState(nodes + 6);
    MOTN_AdoptNodeTransform(nodes + 7);
    MOTN_TranslateNode(nodes + 8);
    MOTN_ApplyAnkleFrame();
    MOTN_TranslateRotateNode(nodes + 9);
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    MOTN_TranslateRotateNode(nodes + 10);
    MOTN_BuildBoneTransform(nodes + 11);
    MOTN_PublishNodeState(nodes + 12);
    MOTN_AdoptNodeTransform(nodes + 13);
    MOTN_TranslateNode(nodes + 14);
    MOTN_ApplyAnkleFrame();
    MOTN_TranslateRotateNode(nodes + 15);
    Matrix4x4_Pop(1);
    MOTN_TranslateRotateNode(nodes + 16);
    MOTN_TranslateRotateNode(nodes + 17);
    MOTN_TranslateRotateNode(nodes + 18);
    Matrix4x4_Pop(1);
    MOTN_ApplyChestTransform(nodes + 19);
    MOTN_AdoptNodeTransform(nodes + 20);
    MOTN_TranslateNode(nodes + 21);
    MOTN_AdjustLookTargets(nodes + 22, 19, 13);
    Matrix4x4_Push(nullptr);
    MOTN_ApplyTransformation(nodes + 22);
    MOTN_AdoptNodeTransform(nodes + 23);
    MOTN_TranslateNode(nodes + 24);
    MOTN_ApplyHeadTransform(nodes + 25);
    MOTN_AdoptNodeTransform(nodes + 26);
    Matrix4x4_Push(nullptr);
    MOTN_TranslateNode(nodes + 27);
    Matrix4x4_Pop(1);
    MOTN_TranslateRotateNode(nodes + 28);
    Matrix4x4_Push(nullptr);
    MOTN_TranslateRotateNode(nodes + 29);
    Matrix4x4_Pop(1);
    MOTN_TranslateRotateNode(nodes + 30);
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    MOTN_TranslateRotateNode(nodes + 31);
    MOTN_BuildBoneTransform(nodes + 32);
    MOTN_PublishNodeState(nodes + 33);
    MOTN_AdoptNodeTransform(nodes + 34);
    MOTN_TranslateNode(nodes + 35);
    MOTN_TranslateRotateNode(nodes + 36);
    Matrix4x4_Pop(1);
    MOTN_TranslateRotateNode(nodes + 37);
    MOTN_BuildBoneTransform(nodes + 38);
    MOTN_PublishNodeState(nodes + 39);
    MOTN_AdoptNodeTransform(nodes + 40);
    MOTN_TranslateNode(nodes + 41);
    MOTN_TranslateRotateNode(nodes + 42);
}

#endif
