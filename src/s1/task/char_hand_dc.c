#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_hand_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/char_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/file_loader_dc.h"
#include <stdio.h>
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include <string.h>
#include <mathf.h>
#include "s1/initialization_dc.h"

#if SHENMUE_IS_DEMO
HandMotionEntry g_handMotionTable[42] = {{"YKA", nullptr}, {"YKB", nullptr}, {"YKD", nullptr},
    {"HGY", nullptr}, {"SYP", nullptr}, {"SYE", nullptr}, {"REN", nullptr},
    {"TOG", nullptr}, {"KW1", nullptr}, {"TOJ", nullptr}, {"SIN", nullptr},
    {"HGR", nullptr}, {"CHA", nullptr}, {"HGC", nullptr}, {"IWA", nullptr},
    {"KOK", nullptr}, {"SYG", nullptr}, {"CHJ", nullptr}, {"WHO", nullptr},
    {"FUK", nullptr}, {"FUB", nullptr}, {"FUC", nullptr}, {"FUD", nullptr},
    {"SFF", nullptr}, {"EIN", nullptr}, {"KOT", nullptr}, {"INE", nullptr},
    {"JKB", nullptr}, {"SAN", nullptr}, {"KEK", nullptr}, {"KIS", nullptr},
    {"SYU", nullptr}, {"JIM", nullptr}, {"BTN", nullptr}, {"ASD", nullptr},
    {"AMG", nullptr}, {"YMG", nullptr}, {"KAS", nullptr}, {"KHI", nullptr},
    {"YWT", nullptr}, {"ACS", nullptr}, {"", nullptr}};

#endif

void HND_UpdateArmShadow(Character *character) {
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    {
    const HandModelWork *const hand = HND_GetRightWork(character);
    if (hand && hand->primaryRoot && hand->renderMode > 0)
        HND_DrawArmShadow(character, 2);
}
}

void HMOT_UpdateFingerTransformsRecursive(int32_t frame, HandAnimationState *animation, int32_t useDeltas, const HandFingerNode **hierarchy,
    const HandBindTransform **bind, const HandFingerCurveSet **curves, Matrix4x4 **output) {
    int32_t child;
    HandFingerNode node;
    node = *(*hierarchy)++;
    {
    Vector3i angles = {0, 0, 0};
    if (node.jointIndex) {
        const float radiansToAngle = 10430.378f;
        angles.x = ((int32_t)((*bind)->value.x * radiansToAngle));
        angles.y = ((int32_t)((*bind)->value.y * radiansToAngle));
        angles.z = ((int32_t)((*bind)->value.z * radiansToAngle));
    }
    {
    Vector3i *const delta = &animation->angleDeltas[node.jointIndex];
    if (useDeltas) {
        int32_t axis;
        for (axis = 0; axis < 3; ++axis)
            (&(angles).x)[axis] = ((int32_t)(((uint32_t)((&(angles).x)[axis])) + (&((*delta)).x)[axis]));
    } else {
        *delta = angles;
        if (*curves) {
            int32_t axis;
            for (axis = 0; axis < 3; ++axis) {
                const HandAngleKeyDescriptor *const key = &(*curves)->axes[axis];
                if (key->count > 0)
                    (&(angles).x)[axis] = HMOT_SampleAngle(key->count, key->keys, frame);
            }
            ++*curves;
        }
        {
        int32_t axis = 0;
        for (; axis < 3; ++axis)
            (&((*delta)).x)[axis] = ((int32_t)(((uint32_t)((&(angles).x)[axis])) - (&((*delta)).x)[axis]));
        }
    }
    if (node.jointIndex)
        MATRIX_CALL(preTranslate)((*bind)->length, 0.0f, 0.0f);
    else
        MATRIX_CALL(preTranslate)((*bind)->value.x, (*bind)->value.y, (*bind)->value.z);
    MATRIX_CALL(RotateAroundZ_Wrapper)(((uint16_t)(angles.z)));
    MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(angles.y)));
    MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(angles.x)));
    GetMatrix((*output)++);
    GetTranslation(&animation->jointPositions[node.jointIndex]);
    ++*bind;
    for (child = node.childCount; child > 0; --child) {
        Matrix4x4_Push(nullptr);
        HMOT_UpdateFingerTransformsRecursive(frame, animation, useDeltas, hierarchy, bind, curves, output);
        MATRIX_CALL(Pop)(1);
    }
}
}
}

void HND_BuildFingerTransforms(int32_t frame, HandAnimationState *animation, Matrix4x4 *matrices) {
    const HandFingerNode *hierarchy = animation->motionDescriptor->hierarchy;
    const HandBindTransform *bind = animation->motionDescriptor->bindTransforms;
    const HandFingerCurveSet *curves = animation->animationCurves;
    const int32_t useDeltas = animation->animationFlags;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    HMOT_UpdateFingerTransformsRecursive(frame, animation, useDeltas, &hierarchy, &bind, &curves, &matrices);
    MATRIX_CALL(Pop)(1);
}

void HND_DeformVertices(HandAnimationState *animation, Matrix4x4 *matrices) {
    BuiltInModelVertex *source;
    BuiltInModelVertex *destination;
    const int8_t *counts;
    const int8_t *indices;
    const float *weights;
    bool mirror;
    int32_t vertex;
    const HandMotionModelHeader *const model = animation->motionDescriptor;
    source = animation->sourceVertices;
    destination = animation->deformedVertices;
    counts = model->influenceCounts;
    indices = model->influenceIndices;
    weights = model->influenceWeights;
    mirror = animation->side == 1 || animation->side == 3;
    for (vertex = animation->vertexCount; vertex > 0; --vertex, ++source, ++destination) {
        int32_t influence;
        Vector3 points[2];
        points[0].x = source->position.y;
        points[0].y = -source->position.x;
        points[0].z = source->position.z;
        points[1].x = source->position.y + source->normal.y;
        points[1].y = -(source->position.x + source->normal.x);
        points[1].z = source->position.z + source->normal.z;
        if (mirror) {
            points[0].z = -points[0].z;
            points[1].z = -points[1].z;
        }
        {
        Vector3 accumulated[2];
        accumulated[0] = points[0];
        accumulated[1] = points[1];
        for (influence = *counts++; influence > 0; --influence) {
            Vector3 local[2];
            int32_t point;
            float weight;
            const int32_t joint = *indices++;
            const Matrix4x4 *const bind = &model->bindTransforms[joint].matrix;
            const Matrix4x4 *const pose = matrices + joint;

            for (point = 0; point < 2; ++point) {
                int32_t axis;
                Vector3 offset;
                offset.x = points[point].x - bind->rows[3].x;
                offset.y = points[point].y - bind->rows[3].y;
                offset.z = points[point].z - bind->rows[3].z;
                for (axis = 0; axis < 3; ++axis) {
                    float value = offset.x * bind->rows[axis].x;
                    value = SHEN_FMA(bind->rows[axis].y, offset.y, value);
                    value = SHEN_FMA(bind->rows[axis].z, offset.z, value);
                    (&(local[point]).x)[axis] = value;
                }
            }
            {
            Vector3 transformed[2];
            transformed[0].x = pose->rows[3].x;
            transformed[0].y = pose->rows[3].y;
            transformed[0].z = pose->rows[3].z;
            transformed[1].x = pose->rows[3].x;
            transformed[1].y = pose->rows[3].y;
            transformed[1].z = pose->rows[3].z;
            {
            int32_t axis = 0;
            for (; axis < 3; ++axis) {
                {
                int32_t point = 0;
                for (; point < 2; ++point) {
                    int32_t row;
                    for (row = 0; row < 3; ++row) {
                        (&(transformed[point]).x)[axis] = SHEN_FMA((&(pose->rows[row]).x)[axis], (&(local[point]).x)[row], (&(transformed[point]).x)[axis]);
                    }
                }
                }
            }
            }
            weight = *weights++;
            {
            int32_t point = 0;
            for (; point < 2; ++point) {
                {
                int32_t axis = 0;
                for (; axis < 3; ++axis) {
                    const float displacement = (&(transformed[point]).x)[axis] - (&(points[point]).x)[axis];
                    (&(accumulated[point]).x)[axis] = SHEN_FMA(weight, displacement, (&(accumulated[point]).x)[axis]);
                }
                }
            }
            }
        }
        }
        accumulated[0].y = -accumulated[0].y;
        accumulated[1].y = -accumulated[1].y;
        if (mirror) {
            accumulated[0].z = -accumulated[0].z;
            accumulated[1].z = -accumulated[1].z;
        }
        destination->position.x = accumulated[0].y;
        destination->position.y = accumulated[0].x;
        destination->position.z = accumulated[0].z;
        destination->normal.x = accumulated[1].y - accumulated[0].y;
        destination->normal.y = accumulated[1].x - accumulated[0].x;
        destination->normal.z = accumulated[1].z - accumulated[0].z;
    }
    }
}

void HND_UpdateFingers(int32_t frame, HandAnimationState *animation, Matrix4x4 *matrices) {
    HND_BuildFingerTransforms(frame, animation, matrices);
    HND_DeformVertices(animation, matrices);
}

void HND_TransformGripVertices(SHEN_CONST Matrix4x4 *matrix, SHEN_CONST BuiltInModelVertex *vertices, Vector3 *output, int32_t count) {
    do {
        int32_t row;
        Vector3 result;
        result.x = matrix->rows[3].x;
        result.y = matrix->rows[3].y;
        result.z = matrix->rows[3].z;
        for (row = 0; row < 3; ++row) {
            int32_t axis;
            for (axis = 0; axis < 3; ++axis) {
                (&(result).x)[axis] = SHEN_FMA((&(matrix->rows[row]).x)[axis], (&(vertices->position).x)[row], (&(result).x)[axis]);
            }
        }
        *output++ = result;
        ++vertices;
    } while (--count > 0);
}

void HND_GetGripTriangleNormal(const Vector3 *first, const Vector3 *second, const Vector3 *third, Vector3 *normal) {
    float square;
    float length;
    Vector3 towardThird;
    towardThird.x = third->x - first->x;
    towardThird.y = third->y - first->y;
    towardThird.z = third->z - first->z;
    {
    Vector3 fromSecond;
    fromSecond.x = first->x - second->x;
    fromSecond.y = first->y - second->y;
    fromSecond.z = first->z - second->z;
    normal->x = fromSecond.y * towardThird.z - fromSecond.z * towardThird.y;
    normal->y = fromSecond.z * towardThird.x - fromSecond.x * towardThird.z;
    normal->z = fromSecond.x * towardThird.y - fromSecond.y * towardThird.x;
    square = normal->y * normal->y;
    square = SHEN_FMA(normal->z, normal->z, square);
    square = SHEN_FMA(normal->x, normal->x, square);
    length = SHEN_SQRT(square);
    normal->z /= length;
    normal->y /= length;
    normal->x /= length;
}
}

float HND_GripEdgeDistanceSquared(const HandProbePoint *start, HandProbePoint *end, const Vector3 *first, const Vector3 *second) {
    float edgeDirection;
    float directionSquare;
    float offsetEdge;
    float edgeSquare;
    float determinant;
    float threshold;
    float radius;
    float distance;
    Vector3 direction;
    direction.x = end->position.x - start->position.x;
    direction.y = end->position.y - start->position.y;
    direction.z = end->position.z - start->position.z;
    {
    Vector3 edge;
    edge.x = second->x - first->x;
    edge.y = second->y - first->y;
    edge.z = second->z - first->z;
    {
    Vector3 offset;
    offset.x = first->x - start->position.x;
    offset.y = first->y - start->position.y;
    offset.z = first->z - start->position.z;
    {
    float offsetDirection = offset.x * direction.x;
    offsetDirection = SHEN_FMA(offset.y, direction.y, offsetDirection);
    offsetDirection = SHEN_FMA(offset.z, direction.z, offsetDirection);
    edgeDirection = edge.x * direction.x;
    edgeDirection = SHEN_FMA(edge.y, direction.y, edgeDirection);
    edgeDirection = SHEN_FMA(edge.z, direction.z, edgeDirection);
    directionSquare = direction.x * direction.x;
    directionSquare = SHEN_FMA(direction.y, direction.y, directionSquare);
    directionSquare = SHEN_FMA(direction.z, direction.z, directionSquare);
    offsetEdge = offset.x * edge.x;
    offsetEdge = SHEN_FMA(offset.y, edge.y, offsetEdge);
    offsetEdge = SHEN_FMA(offset.z, edge.z, offsetEdge);
    edgeSquare = edge.x * edge.x;
    edgeSquare = SHEN_FMA(edge.y, edge.y, edgeSquare);
    edgeSquare = SHEN_FMA(edge.z, edge.z, edgeSquare);
    determinant = edgeDirection * edgeDirection - edgeSquare * directionSquare;
    threshold = 1e-07f;
    radius = start->radius;
    if (determinant > threshold || determinant < -threshold) {
        int32_t axis;
        float radiusDifference;
        float alongProbe = (edgeDirection * offsetEdge - offsetDirection * edgeSquare) / determinant;
        float alongEdge = (directionSquare * offsetEdge - offsetDirection * edgeDirection) / determinant;
        if (alongProbe > 1.0f)
            alongProbe = 1.0f;
        else if (alongProbe < 0.0f)
            alongProbe = 0.0f;
        if (alongEdge > 1.0f)
            alongEdge = 1.0f;
        else if (alongEdge < 0.0f)
            alongEdge = 0.0f;
        for (axis = 0; axis < 3; ++axis)
            (&(offset).x)[axis] = (&(offset).x)[axis] - (&(direction).x)[axis] * alongProbe + (&(edge).x)[axis] * alongEdge;
        radiusDifference = end->radius - radius;
        radius = SHEN_FMA(radiusDifference, alongProbe, radius);
    }
    end->radius = radius;
    distance = offset.x * offset.x;
    distance = SHEN_FMA(offset.y, offset.y, distance);
    distance = SHEN_FMA(offset.z, offset.z, distance);
    return distance;
}
}
}
}

int32_t HND_ClassifyGripPolygons(int8_t *limits, const int16_t *polygons, const Vector3 *vertices, const HandFingerProbe *probes) {
    int32_t stride = 6;
    for (;;) {
        int32_t triangles;
        const int32_t command = *polygons++;
        if (command == -0x8000)
            return stride;
        if (command >= 0) {
            if (!command)
                continue;
            if ((command >= 2 && command <= 7) || (command >= 12 && command <= 15)) {
                const int32_t bytes = *polygons++;
                polygons = ((const int16_t *)(((const SHEN_BYTE *)(polygons)) + bytes));
            } else if (command >= 8 && command <= 11) {
                ++polygons;
            } else if (command >= 16 && command <= 21) {
#if SHENMUE_IS_S1
                stride = command == 16 || command == 19 ? 2 : 6;
#else
                stride = 6;
#endif
                polygons += 2;
            } else if (command >= 24 && command <= 29) {
#if SHENMUE_IS_S1
                stride = command == 24 || command == 27 ? 6 : 10;
#else
                stride = 10;
#endif
                polygons += 2;
            } else {
                __builtin_trap();
                return stride;
            }
            continue;
        }
        triangles = -command - 2;
        if (triangles < 1)
            __builtin_trap();
        do {
            Vector3 normal;
            Vector3 firstEdge;
            Vector3 secondEdge;
            int32_t projection;
            float determinant;
#if SHENMUE_IS_S1
            float epsilon;
#endif
            float determinantReciprocal;
            int32_t edgeAxis;
            float edgeReciprocal;
            int32_t finger;
            const Vector3 *const first = vertices + polygons[0];
            const Vector3 *const second = vertices + *((const int16_t *)(((const SHEN_BYTE *)(polygons)) + stride));
            const Vector3 *const third = vertices + *((const int16_t *)(((const SHEN_BYTE *)(polygons)) + stride * 2));

            HND_GetGripTriangleNormal(first, second, third, &normal);
            firstEdge.x = second->x - first->x;
            firstEdge.y = second->y - first->y;
            firstEdge.z = second->z - first->z;
            secondEdge.x = third->x - first->x;
            secondEdge.y = third->y - first->y;
            secondEdge.z = third->z - first->z;
            projection = 0;
            determinant = secondEdge.x * firstEdge.y - secondEdge.y * firstEdge.x;
#if SHENMUE_IS_S1
            epsilon = 1e-06f;
            if (epsilon > SHEN_FABS(determinant)) {
#else
            if (determinant == 0.0f) {
#endif
                projection = 1;
                determinant = secondEdge.x * firstEdge.z - secondEdge.z * firstEdge.x;
#if SHENMUE_IS_S1
                if (epsilon > SHEN_FABS(determinant)) {
#else
                if (determinant == 0.0f) {
#endif
                    projection = 2;
                    determinant = secondEdge.y * firstEdge.z - secondEdge.z * firstEdge.y;
#if SHENMUE_IS_S1
                    if (epsilon > SHEN_FABS(determinant))
                        projection = -1;
#else
                    if (determinant == 0.0f)
                        projection = -1;
#endif
                }
            }
            determinantReciprocal = projection < 0 ? 1.0f : 1.0f / determinant;
            edgeAxis = 0;
#if SHENMUE_IS_S1
            if (epsilon > SHEN_FABS(firstEdge.x)) {
#else
            if (firstEdge.x == 0.0f) {
#endif
                edgeAxis = 1;
#if SHENMUE_IS_S1
                if (epsilon > SHEN_FABS(firstEdge.y)) {
#else
                if (firstEdge.y == 0.0f) {
#endif
                    edgeAxis = 2;
#if SHENMUE_IS_S1
                    if (epsilon > SHEN_FABS(firstEdge.z))
                        edgeAxis = -1;
#else
                    if (firstEdge.z == 0.0f)
                        edgeAxis = -1;
#endif
                }
            }
            edgeReciprocal = edgeAxis < 0 ? 1.0f : 1.0f / (&(firstEdge).x)[edgeAxis];
            for (finger = 0; finger < 5; ++finger) {
                Vector3 offset;
                float distance;
                float negativeDistance;
                int32_t axis;
                float margin;
                bool inside;
                float square;
                float radius;
                int32_t edge;
                int8_t limit;
                if (limits[finger] < 0)
                    continue;
                {
                const HandFingerProbe *const probe = probes + finger;
                offset.x = probe->start.position.x - first->x;
                offset.y = probe->start.position.y - first->y;
                offset.z = probe->start.position.z - first->z;
                distance = offset.x * normal.x;
                distance = SHEN_FMA(offset.y, normal.y, distance);
                distance = SHEN_FMA(offset.z, normal.z, distance);
                negativeDistance = -distance;
                distance = SHEN_FABS(distance);
                for (axis = 0; axis < 3; ++axis) {
                    (&(offset).x)[axis] = SHEN_FMA(negativeDistance, (&(normal).x)[axis], (&(offset).x)[axis]);
                }
                margin = 0.04f;
                if (!(margin > distance))
                    continue;
                inside = projection >= 0 && edgeAxis >= 0;
                if (inside) {
                    float secondWeight;
                    float thirdWeight;
                    if (!projection)
                        thirdWeight = firstEdge.y * offset.x - firstEdge.x * offset.y;
                    else if (projection == 1)
                        thirdWeight = firstEdge.z * offset.x - firstEdge.x * offset.z;
                    else
                        thirdWeight = firstEdge.z * offset.y - firstEdge.y * offset.z;
                    thirdWeight *= determinantReciprocal;
                    secondWeight = ((&(offset).x)[edgeAxis] - (&(secondEdge).x)[edgeAxis] * thirdWeight) * edgeReciprocal;
                    if (thirdWeight < 0.0f || secondWeight < 0.0f || secondWeight + thirdWeight > 1.0f)
                        inside = false;
                }
                if (!inside)
                    distance = margin;
                square = distance * distance;
                radius = probe->start.radius;
                {
                const Vector3 *edgeStarts[3];
                const Vector3 *edgeEnds[3];
                edgeStarts[0] = first;
                edgeStarts[1] = second;
                edgeStarts[2] = third;
                edgeEnds[0] = second;
                edgeEnds[1] = third;
                edgeEnds[2] = first;
                for (edge = 0; edge < 3; ++edge) {
                    HandProbePoint end;
                    end = probe->end;
                    {
                    const float edgeDistance = HND_GripEdgeDistanceSquared(&probe->start, &end, edgeStarts[edge], edgeEnds[edge]);
                    if (square > edgeDistance) {
                        radius = end.radius;
                        square = edgeDistance;
                    }
                }
                }
                distance = SHEN_SQRT(square);
                limit = 0;
                if (radius + 0.016f > distance) {
                    limit = 1;
                    if (radius + 0.006f > distance) {
                        limit = 2;
                        if (radius > distance) {
                            limits[finger] = -1;
                            continue;
                        }
                    }
                }
                if (limit > limits[finger])
                    limits[finger] = limit;
            }
            }
            }
            polygons = ((const int16_t *)(((const SHEN_BYTE *)(polygons)) + stride));
        } while (--triangles > 0);
        polygons = ((const int16_t *)(((const SHEN_BYTE *)(polygons)) + stride * 2));
    }
}

#if SHENMUE_IS_DEMO

void HND_SetJointAngles16(HandModelWork *hand, const Vector3s *angles, int16_t blendFrames) {
    int32_t joint;
    hand->animation.animationFlags = 1;
    for (joint = 0; joint < 71; ++joint)
        {
    struct Vector3i initialValue0 = {0};
    initialValue0.x = 0;
    initialValue0.y = 0;
    initialValue0.z = 0;
    hand->animation.targetAngleDeltas[joint] = initialValue0;
}
    { int32_t joint = 0;
for (; joint < 19; ++joint)
        {
            Vector3i target;
            target.x = angles[joint].x;
            target.y = angles[joint].y;
            target.z = angles[joint].z;
            hand->animation.targetAngleDeltas[kHandPoseJointIndices[joint]] = target;
        }
}
    hand->animation.blendFrames = blendFrames < 1 ? 1 : blendFrames;
}

#endif

#endif
