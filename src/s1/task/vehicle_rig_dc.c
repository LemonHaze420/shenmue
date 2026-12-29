#include "shenmue_dc.h"
#include "s1/matrix_stack_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/fork_rider_dc.h"
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/fbgg_dc.h"
#endif

#include "s1/model_loader_dc.h"
#include "platform/dc/matrix_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
typedef Mt5Object VehicleRigNode;
typedef BicycleWork VehicleRigWork;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
typedef Mt5Object VehicleRigNode;
typedef FBGGWork VehicleRigWork;
#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/file_loader_dc.h"
#include "s1/lighting_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/sond_dc.h"
#include "platform/dc/sdk_dc.h"

#include "s1/task/vehicle_pedal_set_dc.inc"
#include "s1/task/vehicle_pedal_get_dc.inc"

typedef Mt5Object FBGGModelNode;
#include "s1/task/vehicle_loader_dc.inc"
#endif

static void ApplyNodeTransform(const VehicleRigNode *node) {
    Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
    Matrix4x4_Scale(node->scale.x, node->scale.y, node->scale.z);
    if (node->rotation.z)
        Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(node->rotation.z)));
    if (node->rotation.y)
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(node->rotation.y)));
    if (node->rotation.x)
        Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(node->rotation.x)));
}

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || defined(SHENMUE_S1_SHC))
#if defined(SHENMUE_S1_SHC)
#if SHENMUE_IS_S1
static Vector3 g_vehicleAnkleTargets[2];
#endif

int32_t BuildMOTNNodeWorldTransforms(
    VehicleRigNode *root, const Vector3 *translation, const Vector3i *euler, SHEN_CREF(Vector3) offset, float pitchDegrees) {
#else
int32_t BuildMOTNNodeWorldTransforms(
    VehicleRigNode *root, SHEN_CREF(Vector3) position, SHEN_CREF(Vector3i) rotation, SHEN_CREF(Vector3) offset, float pitchDegrees) {
    const Vector3 *translation = &position;
    const Vector3i *euler = &rotation;
#endif
    int32_t built;
    Vector3 ankleOffset;
    VehicleRigNode *node;
    VehicleRigNode *model;
    VehicleRigNode *parent;
    const Vector3 *scale;
    built = 0;
    ankleOffset.x = 0.0f;
    ankleOffset.y = 0.0f;
    ankleOffset.z = 0.0f;
#if SHENMUE_IS_DEMO
    g_vehicleRiderGlobals.ankleTargets[0] = ankleOffset;
    g_vehicleRiderGlobals.ankleTargets[1] = ankleOffset;
#elif defined(SHENMUE_S1_SHC)
    g_vehicleAnkleTargets[0] = ankleOffset;
    g_vehicleAnkleTargets[1] = ankleOffset;
#else
    g_vehicleRightAnkleTarget = ankleOffset;
    g_vehicleLeftAnkleTarget = ankleOffset;
#endif
#if defined(SHENMUE_S1_SHC)
    ankleOffset.y = 0.05f;
#else
    ankleOffset.y = 0.049999997f;
#endif
    model = root;
    if (model) {
        PushUnitMatrix();
        TranslateVector(translation);
        Matrix4x4_RotateAroundY_Wrapper(euler->y);
        Matrix4x4_RotateAroundZ_Wrapper(euler->z);
        Matrix4x4_RotateAroundX_Wrapper(euler->x - (((int32_t)(pitchDegrees * 8192.0f / 45.0f)) & 0xFFFF));
        scale = &offset;
        Matrix4x4_preTranslate(scale->x, scale->y, scale->z);
        TranslateVector(&model->position);
        scale = &model->scale;
        Matrix4x4_Scale(scale->x, scale->y, scale->z);
        if (model->rotation.z)
            Matrix4x4_RotateAroundZ_Wrapper(model->rotation.z);
        if (model->rotation.y)
            Matrix4x4_RotateAroundY_Wrapper(model->rotation.y);
        if (model->rotation.x)
            Matrix4x4_RotateAroundX_Wrapper(model->rotation.x);
        node = shenGetNodeByChildIdx(root, 14);
        if (node) {
            parent = node->parent;
            if (parent && model != parent) {
                TranslateVector(&parent->position);
                scale = &parent->scale;
                Matrix4x4_Scale(scale->x, scale->y, scale->z);
                if (parent->rotation.z)
                    Matrix4x4_RotateAroundZ_Wrapper(parent->rotation.z);
                if (parent->rotation.y)
                    Matrix4x4_RotateAroundY_Wrapper(parent->rotation.y);
                if (parent->rotation.x)
                    Matrix4x4_RotateAroundX_Wrapper(parent->rotation.x);
            }
            TranslateVector(&node->position);
            scale = &node->scale;
            Matrix4x4_Scale(scale->x, scale->y, scale->z);
            if (node->rotation.z)
                Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
            if (node->rotation.y)
                Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
            if (node->rotation.x)
                Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
            node = shenGetNodeByChildIdx(root, 8);
            if (node) {
                built = 1;
                Matrix4x4_Push(nullptr);
                TranslateVector(&node->position);
                scale = &node->scale;
                Matrix4x4_Scale(scale->x, scale->y, scale->z);
                if (node->rotation.z)
                    Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
                if (node->rotation.y)
                    Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
                if (node->rotation.x)
                    Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
#if SHENMUE_IS_DEMO
                Matrix4x4_TransformPoint(&ankleOffset, &g_vehicleRiderGlobals.ankleTargets[0]);
#elif defined(SHENMUE_S1_SHC)
                Matrix4x4_TransformPoint(&ankleOffset, &g_vehicleAnkleTargets[0]);
#else
                Matrix4x4_TransformPoint(&ankleOffset, &g_vehicleRightAnkleTarget);
#endif
                Matrix4x4_Pop(1);
            }
            node = shenGetNodeByChildIdx(root, 13);
            if (node) {
                built = 1;
                TranslateVector(&node->position);
                scale = &node->scale;
                Matrix4x4_Scale(scale->x, scale->y, scale->z);
                if (node->rotation.z)
                    Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
                if (node->rotation.y)
                    Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
                if (node->rotation.x)
                    Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
#if SHENMUE_IS_DEMO
                Matrix4x4_TransformPoint(&ankleOffset, &g_vehicleRiderGlobals.ankleTargets[1]);
#elif defined(SHENMUE_S1_SHC)
                Matrix4x4_TransformPoint(&ankleOffset, &g_vehicleAnkleTargets[1]);
#else
                Matrix4x4_TransformPoint(&ankleOffset, &g_vehicleLeftAnkleTarget);
#endif
            }
        }
        Matrix4x4_Pop(1);
    }
    return built;
}
#else
int32_t BuildMOTNNodeWorldTransforms(
    VehicleRigNode *root, SHEN_CREF(Vector3) translation, SHEN_CREF(Vector3i) euler, SHEN_CREF(Vector3) offset, float pitchDegrees) {
        Vector3 *rightAnkle;
        Vector3 *leftAnkle;
        int32_t built;
    int32_t pitch;
    const Vector3 ankleOffset = {0.0f, 0.049999997f, 0.0f};
    rightAnkle = &(g_vehicleRiderGlobals.ankleTargets[0]);
    leftAnkle = &(g_vehicleRiderGlobals.ankleTargets[1]);
    built = 0;
    (*rightAnkle).x = 0.0f;
    (*rightAnkle).y = 0.0f;
    (*rightAnkle).z = 0.0f;
    (*leftAnkle).x = 0.0f;
    (*leftAnkle).y = 0.0f;
    (*leftAnkle).z = 0.0f;
    if (!root)
        return 0;
    PushUnitMatrix();
    Matrix4x4_preTranslate(translation.x, translation.y, translation.z);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(euler.y)));
    Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(euler.z)));
    pitch = ((uint16_t)(((int32_t)(pitchDegrees * 8192.0f / 45.0f))));
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(euler.x - pitch)));
    Matrix4x4_preTranslate(offset.x, offset.y, offset.z);
    ApplyNodeTransform(root);
    {
        VehicleRigNode *const lean = shenGetNodeByChildIdx(root, 14);
        if (lean) {
            if (lean->parent) {
                const VehicleRigNode *const parent = lean->parent;
                if (parent != root)
                    ApplyNodeTransform(parent);
            }
            ApplyNodeTransform(lean);
            {
                VehicleRigNode *const rightPedal = shenGetNodeByChildIdx(root, 8);
                if (rightPedal) {
                    built = 1;
                    Matrix4x4_Push(nullptr);
                    ApplyNodeTransform(rightPedal);
                    Matrix4x4_TransformPoint(&ankleOffset, rightAnkle);
                    Matrix4x4_Pop(1);
                }
            }
            {
                VehicleRigNode *const leftPedal = shenGetNodeByChildIdx(root, 13);
                if (leftPedal) {
                    built = 1;
                    ApplyNodeTransform(leftPedal);
                    Matrix4x4_TransformPoint(&ankleOffset, leftAnkle);
                }
            }
        }
        Matrix4x4_Pop(1);
        return built;
    }
    }
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
Vector3 *VEHI_GetAnkleTarget(int32_t side) {
    if (side > 1 || side < 0)
        return nullptr;
    return &g_vehicleAnkleTargets[side];
}

#undef fabsf
extern float fabsf(float);

uint32_t VEHI_GetPathHeading(float x, float z) {
    const float epsilon = 0.001f;
    uint32_t angle;
    if (!(epsilon > __builtin_fabsf(x) && epsilon > __builtin_fabsf(z))) {
        angle = ArcTan2Fixed(x, z);
    } else if (epsilon > SHEN_FABS(x) && epsilon > SHEN_FABS(z)) {
        angle = 0;
    } else if (epsilon > SHEN_FABS(x)) {
        angle = ArcTan2Fixed(epsilon, z);
    } else {
        angle = ArcTan2Fixed(x, epsilon);
    }
    return angle;
}
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || defined(SHENMUE_S1_SHC))
int32_t FBGG_CaptureModelNodePositions(VehicleRigNode *model, VehicleRigWork *work) {
    VehicleRigNode *node;
    node = shenGetNodeByChildIdx(model, 22);
    if (!node)
        return VEHI_GetModelRideMode(model);
    Recursive_TranslateScaleRotate_LocalToWorld(node, &work->modelNode22Position);
    node = shenGetNodeByChildIdx(model, 17);
    if (!node)
        return VEHI_GetModelRideMode(model);
    Recursive_TranslateScaleRotate_LocalToWorld(node, &work->modelNode17Position);
    node = shenGetNodeByChildIdx(model, 15);
    if (!node)
        return VEHI_GetModelRideMode(model);
    Recursive_TranslateScaleRotate_LocalToWorld(node, &work->modelNode15Position);
    return 0;
}
#else
int32_t FBGG_CaptureModelNodePositions(VehicleRigNode *model, VehicleRigWork *work) {
    size_t index;
    const int16_t nodes[3] = {22, 17, 15};
    Vector3 *outputs[3];
    outputs[0] = &work->modelNode22Position;
    outputs[1] = &work->modelNode17Position;
    outputs[2] = &work->modelNode15Position;
    for (index = 0; index < 3; ++index) {
        VehicleRigNode *const node = shenGetNodeByChildIdx(model, nodes[index]);
        if (!node) {
            return VEHI_GetModelRideMode(model);
        }
        Recursive_TranslateScaleRotate_LocalToWorld(node, &(*outputs[index]));
    }
    return 0;
}
#endif

void Recursive_TranslateScaleRotate_LocalToWorld(const VehicleRigNode *node, Vector3 *output) {
    (*output).x = 0.0f;
    (*output).y = 0.0f;
    (*output).z = 0.0f;
    PushUnitMatrix();
    Recursive_TranslateScaleRotate(node);
    Matrix4x4_TransformPoint(output, output);
    Matrix4x4_Pop(1);
}

int32_t VEHI_GetModelRideMode(Mt5Object *model) {
    Mt5Object *node = shenGetNodeByChildIdx(model, 10);
    if (!node)
        return 2;
    return 1;
}
