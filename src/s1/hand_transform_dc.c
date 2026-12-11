#include "s1/task/char_hand_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/model_loader_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

HandFingerProbe g_handFingerProbes[5];
int16_t g_handGripProbeIndex;

void HND_TransformJointOutputs(const Matrix4x4 *root, Vector3 *positions, Matrix4x4 *extraMatrices, const HandFingerNode *hierarchy) {
    int32_t index;
    const Matrix4x4 *matrix = ((const Matrix4x4 *)(g_handNodePoolPrimary));
    for (index = 0; index < 71; ++index, ++positions, ++hierarchy, ++matrix) {
        int32_t joint;
        int32_t probeIndex;
        MATRIX_CALL(preTranslate)(positions->x, positions->y, positions->z);
        GetTranslation(positions);
        LoadMatrix(root);
        joint = hierarchy->jointIndex;
        MATRIX_CALL(Multiply)(matrix);
        if (extraMatrices && kHandJointMatrixIndices[joint] >= 0)
            GetMatrix(extraMatrices + kHandJointMatrixIndices[joint]);
        probeIndex = kHandJointProbeIndices[joint];
        if (probeIndex >= 0) {
            const HandFingerProbe *const authored = &kHandFingerProbes[probeIndex];
            HandFingerProbe *const probe = &g_handFingerProbes[probeIndex];
            Matrix4x4_Push(nullptr);
            MATRIX_CALL(preTranslate)(authored->start.position.x, authored->start.position.y, authored->start.position.z);
            GetTranslation(&probe->start.position);
            probe->start.radius = authored->start.radius;
            MATRIX_CALL(Pop)(1);
            MATRIX_CALL(preTranslate)(authored->end.position.x, authored->end.position.y, authored->end.position.z);
            GetTranslation(&probe->end.position);
            probe->end.radius = authored->end.radius;
        }
        LoadMatrix(root);
    }
}

void HND_CaptureRootTransform(Character *character, HandModelWork *hand) {
    if (hand->animation.side == 1 || hand->animation.side == 2) {
        LoadMatrix(GetTransformForFACE_ForSpecificChara(character, hand->animation.side == 1 ? 12 : 18));
        {
        Mt5Object *const root = hand->primaryRoot;
        if (root) {
            MATRIX_CALL(preTranslate)(root->position.x, root->position.y, root->position.z);
            CHAR_RotateHierarchyXYZ(root->rotation.x, root->rotation.y, root->rotation.z);
        }
    }
    } else {
        Vector3 position;
        Vector3i rotation;
        const int16_t nodeKind = hand->animation.side == 3 ? 13 : 8;
        njUnitMatrix(nullptr);

        CHAR_GetLocalPosition(character, &position);
        CHAR_GetLocalRotation(character, &rotation);
        MATRIX_CALL(preTranslate)(position.x, position.y, position.z);
        CHAR_RotateHierarchyXYZ(rotation.x, rotation.y, rotation.z);
#if SHENMUE_IS_S1
        {
        Mt5Object *node = ((Mt5Object *)(character->model));
        for (; node; node = node->child) {
#else
        {
        Mt5Object *node = ((Mt5Object *)(character->attachmentControl));
        for (; node; node = node->child) {
#endif
            MATRIX_CALL(preTranslate)(node->position.x, node->position.y, node->position.z);
            CHAR_RotateHierarchyXYZ(node->rotation.x, node->rotation.y, node->rotation.z);
            if (node->kind == nodeKind)
                break;
        }
        }
    }
}

#if SHENMUE_IS_S1

void HND_NormalizeEulerAngles(Vector3i *angles) {
    angles->x = ((int16_t)(angles->x));
    angles->y = ((int16_t)(angles->y));
    angles->z = ((int16_t)(angles->z));
}

void HND_ExtractEulerAngles(Vector3i *angles) {
    float sine;
    int32_t currentCount;
    int32_t alternativeCount;
    int32_t axis;
    Matrix4x4 matrix;
    GetMatrix(&matrix);
    sine = -matrix.rows[0].z;
    if (sine > kHandEulerSingularityLimit) {
        angles->x = ((int32_t)(ArcTan2Fixed(matrix.rows[1].x, matrix.rows[1].y)));
        angles->y = 0x4000;
        angles->z = 0;
    } else if (sine < -kHandEulerSingularityLimit) {
        angles->x = ((int32_t)(ArcTan2Fixed(-matrix.rows[1].x, matrix.rows[1].y)));
        angles->y = 0xc000;
        angles->z = 0;
    } else {
        const float cosine = SHEN_DC_SQRTF(1.0f - sine * sine);
        const float y = matrix.rows[0].y / cosine;
        const float x = matrix.rows[0].x / cosine;
        angles->x = ((int32_t)(ArcTan2Fixed(matrix.rows[1].z / cosine, matrix.rows[2].z / cosine)));
        angles->y = ((int32_t)(ArcTan2Fixed(sine, cosine)));
        angles->z = ((int32_t)(ArcTan2Fixed(y, x)));
    }
    if (((uint16_t)(angles->x)) >= 0x8000U && ((uint16_t)(angles->z)) >= 0x8000U) {
        angles->x = ((uint16_t)(angles->x)) - 0x8000;
        angles->y = 0x8000 - ((uint16_t)(angles->y));
        angles->z = ((uint16_t)(angles->z)) - 0x8000;
    }
    {
    int32_t current[3];
    current[0] = angles->x;
    current[1] = angles->y;
    current[2] = angles->z;
    {
    int32_t alternative[3];
    alternative[0] = angles->x + 0x8000;
    alternative[1] = 0x8000 - angles->y;
    alternative[2] = angles->z + 0x8000;
    currentCount = 0;
    alternativeCount = 0;
    for (axis = 0; axis < 3; ++axis) {
        const int32_t first = ((int16_t)(current[axis]));
        const int32_t second = ((int16_t)(alternative[axis]));
        if ((first < 0 ? -first : first) > 0x4000)
            ++currentCount;
        if ((second < 0 ? -second : second) > 0x4000)
            ++alternativeCount;
    }
    if (alternativeCount < currentCount) {
        angles->x -= 0x8000;
        angles->y = 0x8000 - angles->y;
        angles->z -= 0x8000;
    }
    HND_NormalizeEulerAngles(angles);
}
}
}

void HND_GetComposedRootRotation(HandModelWork *hand, Vector3i *rotation) {
    int32_t *const z = &rotation->z;
    int32_t *const y = &rotation->y;
    int32_t *const x = &rotation->x;
    Mt5Object *const root = hand->primaryRoot;
    if (!root) {
        *z = 0;
        *y = 0;
        *x = 0;
        return;
    }
    HND_GetRootRotation(hand, ((Vector3i *)(x)));
    {
    const Mt5Object *const parent = root->parent;
    if (!parent)
        return;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    {
    const Vector3i *const parentRotation = &parent->rotation;
    CHAR_RotateHierarchyXYZ(parentRotation->x, parentRotation->y, parentRotation->z);
    }
    CHAR_RotateHierarchyXYZ(*x, *y, *z);
    HND_ExtractEulerAngles(((Vector3i *)(x)));
    MATRIX_CALL(Pop)(1);
}
}

void HND_SetComposedRootRotation(HandModelWork *hand, int32_t x, int32_t y, int32_t z) {
    Vector3i rotation;
    Mt5Object *const root = hand->primaryRoot;
    if (!root)
        return;
    rotation.x = x;
    rotation.y = y;
    rotation.z = z;
    HND_NormalizeEulerAngles(&rotation);
    {
    Mt5Object *const parent = root->parent;
    if (parent) {
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        parent->rotation.x = rotation.x / 2;
        CHAR_RotateHierarchyXYZ(parent->rotation.x, parent->rotation.y, parent->rotation.z);
        njInvertMatrix(nullptr);
        CHAR_RotateHierarchyXYZ(rotation.x, rotation.y, rotation.z);
        HND_ExtractEulerAngles(&rotation);
        MATRIX_CALL(Pop)(1);
    }
    HND_SetRootRotation(hand, rotation.x, rotation.y, rotation.z);
}
}

#endif

void HND_GetDisplayedRootRotation(Character *character, int32_t right, Vector3i *rotation) {
    int32_t mode;
    Mt5Object *root;
    rotation->x = 0;
    rotation->y = 0;
    rotation->z = 0;
#if SHENMUE_IS_S1
    {
    Mt5Object *const model = ((Mt5Object *)(character->model));
#else
    {
    Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
#endif
    if (!model)
        return;
    {
    HandModelWork *const hand = right ? HND_GetRightWork(character) : HND_GetLeftWork(character);
    mode = 0;
    root = nullptr;
    if (hand) {
        mode = hand->renderMode;
        if (mode > 0)
            root = hand->primaryRoot;
    }
    if (!root && !mode)
        root = shenGetNodeByChildIdx(model, right ? -65 : -66);
    if (root)
        *rotation = root->rotation;
}
}
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int16_t kHandJointMatrixIndices[71] = {-1, -1, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, 1, 2, 3, -1, 4, 5, 6, -1, 7, 8, 9, -1, 10, 11, 12, -1, 13, 14, 15, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int16_t kHandJointProbeIndices[71] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, 0, -1, -1, -1, 1, -1, -1, -1, 2, -1, -1, -1, 3, -1, -1, -1, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const HandFingerProbe kHandFingerProbes[5] = {
    {{{0.012999999f, 0.005f, -0.0059999996f}, 0.012999999f}, {{-0.01f, 0.0029999998f, -0.005f}, 0.012999999f}},
    {{{0.015f, 0.005f, 0.0f}, 0.010799999f}, {{0.0f, 0.0029999998f, 0.0f}, 0.010799999f}},
    {{{0.018f, 0.005f, 0.0f}, 0.010799999f}, {{0.0f, 0.0029999998f, 0.0f}, 0.010799999f}},
    {{{0.022999998f, 0.0039999997f, 0.0f}, 0.0116f}, {{0.0f, 0.0029999998f, 0.0f}, 0.0116f}},
    {{{0.015f, 0.0029999998f, -0.0009999999f}, 0.0106f}, {{0.0f, 0.0009999999f, -0.0009999999f}, 0.0106f}}};
#endif
